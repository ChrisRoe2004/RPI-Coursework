#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>

extern int game_token;
extern int total_wins;
extern int total_losses;
extern char **words;

#define MAX_GAMES 1000
#define MAX_WORD_LEN 7
#define MAX_GUESSES 7
#define MAX_MSG_LEN 16

typedef struct {
    int token;
    int guesses_left;
    char *answer;
    struct sockaddr_in client;
    socklen_t addr_len;
    int active;
} Game;

Game *games;
int sockfd;
int running = 1;
char **word_list;

typedef struct {
    int token;
    char *answer;
    int ended;
} GameSummary;

GameSummary *completed_games = NULL;
int completed_count = 0;

void shutdown_server() {
    fprintf(stdout, "SIGUSR1 received; Wordle server shutting down...\n");
    fflush(stdout);
    running = 0;

    close(sockfd);

    // Add all active games to completed_games as losses
    for (int i = 0; i < MAX_GAMES; ++i) {
        if ((*(games + i)).active) {
            (*(games + i)).active = 0;


            completed_games = realloc(completed_games, (completed_count + 1) * sizeof(GameSummary));
            (completed_games + completed_count)->token = (*(games + i)).token;
            (completed_games + completed_count)->answer = (*(games + i)).answer;
            (completed_games + completed_count)->ended = 0;
            ++completed_count;
        }
    }

    // Sort completed_games by token
    for (int i = 0; i < completed_count - 1; ++i) {
        for (int j = i + 1; j < completed_count; ++j) {
            if ((completed_games + i)->token > (completed_games + j)->token) {
                GameSummary temp = *(completed_games + i);
                *(completed_games + i) = *(completed_games + j);
                *(completed_games + j) = temp;
            }
        }
    }

    // Print game over messages only for games that were not won
    for (int i = 0; i < completed_count; ++i) {
        if ((completed_games + i)->ended == 0) {
            printf("GAME %d: Game over; word was %s!\n",
                   (completed_games + i)->token,
                   (completed_games + i)->answer);
            fflush(stdout);
        }
    }

    // Build words list
    words = realloc(words, (completed_count + 1) * sizeof(char *));
    for (int i = 0; i < completed_count; ++i) {
        *(words + i) = calloc(strlen((completed_games + i)->answer) + 1, sizeof(char));
        strcpy(*(words + i), (completed_games + i)->answer);
    }
    *(words + completed_count) = NULL;

    free(completed_games);
}



void ignore_signal() {}

int find_game(int token) {
    int i;
    for (i = 0; i < MAX_GAMES; ++i) {
        if ((*(games + i)).active && (*(games + i)).token == token) return i;
    }
    return -1;
}

void downcase(char *s) {
    while (*s) {
        *s = tolower(*s);
        ++s;
    }
}

int is_valid_word(const char *guess) {
    char **ptr = word_list;
    while (*ptr) {
        if (strcmp(*ptr, guess) == 0) return 1;
        ++ptr;
    }
    return 0;
}

void evaluate_guess(const char *guess, const char *answer, char *result) {
    char *used = calloc(MAX_WORD_LEN, sizeof(char));
    char *ans_cpy = calloc(MAX_WORD_LEN, sizeof(char));

    int i;
    for (i = 0; i < 5; ++i) {
        *(used + i) = 0;
        *(ans_cpy + i) = *(answer + i);
        *(result + i) = '-';
    }
    *(result + 5) = '\0';

    for (i = 0; i < 5; ++i) {
        if (*(guess + i) == *(answer + i)) {
            *(result + i) = toupper(*(guess + i));
            *(used + i) = 1;
        }
    }

    for (i = 0; i < 5; ++i) {
        if (*(result + i) == '-') {
            int j;
            for (j = 0; j < 5; ++j) {
                if (*(used + j) == 0 && *(guess + i) == *(answer + j)) {
                    *(result + i) = *(guess + i);
                    *(used + j) = 1;
                    break;
                }
            }
        }
    }
    free(used);
    free(ans_cpy);
}

int wordle_server(int argc, char **argv) {
    if (argc != 5) {
        fprintf(stderr, "ERROR: Invalid argument(s)\n");
        fprintf(stderr, "USAGE: ./hw4.out <UDP-server-port> <word-file-path> <num-words> <seed>\n");
        exit(EXIT_FAILURE);
    }

    int port = atoi(*(argv + 1));
    char *file_path = *(argv + 2);
    int num_words = atoi(*(argv + 3));
    int seed = atoi(*(argv + 4));

    FILE *fp = fopen(file_path, "r");
    if (!fp) {
        perror("ERROR: fopen failed");
        exit(EXIT_FAILURE);
    }

    word_list = realloc(word_list, (num_words + 1) * sizeof(char *));
    if (!word_list) {
        perror("ERROR: realloc failed");
        exit(EXIT_FAILURE);
    }

    char *buffer = calloc(MAX_WORD_LEN, sizeof(char));
    int i = 0;
    while (fgets(buffer, MAX_WORD_LEN, fp) && i < num_words) {
        *(buffer + strcspn(buffer, "\n")) = '\0';
        downcase(buffer);
        *(word_list + i) = calloc(strlen(buffer) + 1, sizeof(char));
        strcpy(*(word_list + i), buffer);
        ++i;
    }
    *(word_list + i) = NULL;
    fclose(fp);
    free(buffer);

    printf("Opened %s; read %d valid words\n", file_path, num_words);
    printf("Wordle UDP server started\n");

    signal(SIGINT, ignore_signal);
    signal(SIGTERM, ignore_signal);
    signal(SIGUSR2, ignore_signal);
    signal(SIGUSR1, shutdown_server);

    srand(seed);
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    struct sockaddr_in server_addr, client_addr;
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    char *zero_ptr = (char *)server_addr.sin_zero;
    long unsigned int j;
    for (j = 0; j < sizeof(server_addr.sin_zero); ++j) {
        *(zero_ptr + j) = 0;
    }

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    games = calloc(MAX_GAMES, sizeof(Game));

    while (running) {
        char *msg = calloc(MAX_MSG_LEN, sizeof(char));
        socklen_t len = sizeof(client_addr);
        int n = recvfrom(sockfd, msg, MAX_MSG_LEN, 0, (struct sockaddr *)&client_addr, &len);
        if (n <= 0) {
            free(msg);
            continue;
        }

        if (n == 3 && strncmp(msg, "NEW", 3) == 0) {
            int id = ++game_token;
            for (i = 0; i < MAX_GAMES; ++i) {
                if ((*(games + i)).active == 0) break;
            }
            if (i < MAX_GAMES) {
                (*(games + i)).token = id;
                (*(games + i)).guesses_left = MAX_GUESSES - 1;
                (*(games + i)).answer = *(word_list + (rand() % num_words));
                (*(games + i)).client = client_addr;
                (*(games + i)).addr_len = len;
                (*(games + i)).active = 1;

                int net_token = htonl(id);
                printf("New game request; assigned game token %d\n", id);
                sendto(sockfd, &net_token, sizeof(int), 0, (struct sockaddr *)&client_addr, len);
            }
            free(msg);

            
        } else if (n == 9) {
            int token;
            memcpy(&token, msg, sizeof(int));
            token = ntohl(token);
            
            char *guess = calloc(6, sizeof(char));
            memcpy(guess, msg + 4, 5);
            *(guess + 5) = '\0';
            downcase(guess);

            printf("GAME %d: Received guess: %s\n", token, guess);
            fflush(stdout);

            int idx = find_game(token);
            if (idx == -1) continue;

            char *response = calloc(12, sizeof(char));
            int net_token = htonl(token);   
            memcpy(response, &net_token, sizeof(int));
            char *res = response + 4;

            if (!is_valid_word(guess)) {
                *res = 'N';
                *(short *)(res + 1) = htons((*(games + idx)).guesses_left);
                memcpy(res + 3, "?????", 5);
                if ((*(games + idx)).guesses_left != 1) {
                    printf("GAME %d: Invalid guess; sending reply: ????? (%d guesses left)\n", token, (*(games + idx)).guesses_left);
                }
                else {
                    printf("GAME %d: Invalid guess; sending reply: ????? (%d guess left)\n", token, (*(games + idx)).guesses_left);
                }
                fflush(stdout);
            } else {
                (*(games + idx)).guesses_left--;
                *res = 'Y';
                *(short *)(res + 1) = htons((*(games + idx)).guesses_left);
                evaluate_guess(guess, (*(games + idx)).answer, res + 3);
                
                if ( (*(games + idx)).guesses_left != 1) {
                    printf("GAME %d: Sending reply: %s (%d guesses left)\n", token, res + 3, (*(games + idx)).guesses_left);
                }
                else {
                    printf("GAME %d: Sending reply: %s (%d guess left)\n", token, res + 3, (*(games + idx)).guesses_left);
                }
                fflush(stdout);
                
                if (strcmp(guess, (*(games + idx)).answer) == 0 || (*(games + idx)).guesses_left == 0) {
                    (*(games + idx)).active = 0;

                    // Update win/loss counters
                    int player_won = strcmp(guess, (*(games + idx)).answer) == 0;
                    if (player_won) total_wins++;
                    else total_losses++;

                    // Add to completed_games
                    completed_games = realloc(completed_games, (completed_count + 1) * sizeof(GameSummary));
                    (completed_games + completed_count)->token = (*(games + idx)).token;
                    (completed_games + completed_count)->answer = (*(games + idx)).answer;
                    (completed_games + completed_count)->ended = 1;
                    ++completed_count;

                    printf("GAME %d: Game over; word was %s!\n", token, (*(games + idx)).answer);
                    fflush(stdout);
                } 
            }
            sendto(sockfd, response, 12, 0, (struct sockaddr *)&client_addr, len);

            free(msg);
            free(guess);
            free(response);
        }
    }

    
    free(games);
    int k = 0;
    while (*(word_list + k)) {
        free(*(word_list + k));
        ++k;
    }
    free(word_list);
    close(sockfd);
    return(EXIT_SUCCESS);
}