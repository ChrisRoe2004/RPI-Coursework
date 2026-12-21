#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>

// External global variables
extern long next_thread_number;
extern int max_squares;
extern int total_open_tours;
extern int total_closed_tours;

// Mutex for thread synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Structure to pass thread data
typedef struct {
    int m;              // board rows
    int n;              // board columns
    int r;              // current row
    int c;              // current column
    int move_num;       // current move number
    int** board;        // board state
    long thread_id;     // thread identifier
    int start_r;        // starting row (for closed tour check)
    int start_c;        // starting column (for closed tour check)
} ThreadData;

int *moves = NULL;

// Function to allocate board
int** allocate_board(int m, int n) {
    int** board = (int**)calloc(m, sizeof(int*));
    if (!board) return NULL;
    
    for (int i = 0; i < m; i++) {
        *(board + i) = (int*)calloc(n, sizeof(int));
        if (!*(board + i)) {
            // Cleanup if allocation fails
            for (int j = 0; j < i; j++) {
                free(*(board + j));
            }
            free(board);
            return NULL;
        }
    }
    return board;
}

// Function to free board
void free_board(int** board, int m) {
    for (int i = 0; i < m; i++) {
        free(*(board + i));
    }
    free(board);
}

// Function to copy board
int** copy_board(int** src, int m, int n) {
    int** dest = allocate_board(m, n);
    if (!dest) return NULL;
    
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            *(*(dest + i) + j) = *(*(src + i) + j);
        }
    }
    return dest;
}

// Function to check if move is valid
bool is_valid_move(int r, int c, int m, int n, int** board) {
    return (r >= 0 && r < m && c >= 0 && c < n && *(*(board + r) + c) == 0);
}

// Function to count possible moves
int count_possible_moves(int r, int c, int m, int n, int** board) {
    int count = 0;
    for (int i = 0; i < 8; i++) {
        int new_r = r + *(moves + i*2 + 0);
        int new_c = c + *(moves + i*2 + 1);
        if (is_valid_move(new_r, new_c, m, n, board)) {
            count++;
        }
    }
    return count;
}

// Thread function to explore moves
void* explore_moves(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int m = data->m;
    int n = data->n;
    int r = data->r;
    int c = data->c;
    int move_num = data->move_num;
    int** board = data->board;
    long thread_id = data->thread_id;
    int start_r = data->start_r;
    int start_c = data->start_c;

    thread_id = thread_id;

    // Mark current position
    *(*(board + r) + c) = move_num;

    // Check for knight's tour completion
    if (move_num == m * n) {
        // Check if it's a closed tour
        bool is_closed = false;
        for (int i = 0; i < 8; i++) {
            int new_r = r + *(moves + i*2 + 0);
            int new_c = c + *(moves + i*2 + 1);
            if (new_r == start_r && new_c == start_c) {
                is_closed = true;
                break;
            }
        }

        // Update global variables with mutex
        pthread_mutex_lock(&mutex);
        if (is_closed) {
            total_closed_tours++;
#ifndef QUIET
            if (thread_id == 0)
                printf("MAIN: Found a closed knight's tour; incremented total_closed_tours\n");
            else
                printf("T%ld: Found a closed knight's tour; incremented total_closed_tours\n", thread_id);
#endif
        } else {
            total_open_tours++;
#ifndef QUIET
            if (thread_id == 0)
                printf("MAIN: Found an open knight's tour; incremented total_open_tours\n");
            else
                printf("T%ld: Found an open knight's tour; incremented total_open_tours\n", thread_id);
#endif
        }
        max_squares = move_num;
        pthread_mutex_unlock(&mutex);
        
        free_board(board, m);
        free(data);
        pthread_exit(NULL);
    }

    // Count possible moves
    int possible_moves = count_possible_moves(r, c, m, n, board);

    // If no moves left, dead end
    if (possible_moves == 0) {
        pthread_mutex_lock(&mutex);
        if (move_num > max_squares) {
            max_squares = move_num;
        }
        pthread_mutex_unlock(&mutex);
        
#ifndef QUIET
        if (thread_id == 0)
            printf("MAIN: Dead end at move #%d\n", move_num);
        else
            printf("T%ld: Dead end at move #%d\n", thread_id, move_num);
#endif
        
        free_board(board, m);
        free(data);
        pthread_exit(NULL);
    }

    // If only one move, continue without creating new thread
    if (possible_moves == 1) {
        for (int i = 0; i < 8; i++) {
            int new_r = r + *(moves + i*2 + 0);
            int new_c = c + *(moves + i*2 + 1);
            if (is_valid_move(new_r, new_c, m, n, board)) {
                data->r = new_r;
                data->c = new_c;
                data->move_num = move_num + 1;
                explore_moves(data);
                return NULL;
            }
        }
    }

    // Multiple moves - create child threads
#ifndef QUIET
    if (thread_id == 0)
        printf("MAIN: %d possible moves after move #%d; creating %d child threads...\n", 
              possible_moves, move_num, possible_moves);
    else
        printf("T%ld: %d possible moves after move #%d; creating %d child threads...\n", 
              thread_id, possible_moves, move_num, possible_moves);
#endif

    pthread_t* threads = (pthread_t*)calloc(possible_moves, sizeof(pthread_t));
    if (!threads) {
        perror("ERROR: calloc failed");
        free_board(board, m);
        free(data);
        pthread_exit(NULL);
    }

    // Array to store child thread IDs
    long* child_thread_ids = (long*)calloc(possible_moves, sizeof(long));
    if (!child_thread_ids) {
        perror("ERROR: calloc failed");
        free(threads);
        free_board(board, m);
        free(data);
        pthread_exit(NULL);
    }

    int thread_index = 0;
    for (int i = 0; i < 8; i++) {
        int new_r = r + *(moves + i*2 + 0);
        int new_c = c + *(moves + i*2 + 1);
        
        if (is_valid_move(new_r, new_c, m, n, board)) {
            // Create new thread data
            ThreadData* new_data = (ThreadData*)calloc(1, sizeof(ThreadData));
            if (!new_data) {
                perror("ERROR: calloc failed");
                continue;
            }
            
            new_data->m = m;
            new_data->n = n;
            new_data->r = new_r;
            new_data->c = new_c;
            new_data->move_num = move_num + 1;
            new_data->board = copy_board(board, m, n);
            new_data->start_r = start_r;
            new_data->start_c = start_c;
            
            // Assign thread number with mutex
            pthread_mutex_lock(&mutex);
            new_data->thread_id = next_thread_number++;
            *(child_thread_ids+thread_index) = new_data->thread_id;  // Store the ID
            pthread_mutex_unlock(&mutex);
            
            // Create thread
            if (pthread_create(threads + thread_index, NULL, explore_moves, new_data) != 0) {
                perror("ERROR: pthread_create failed");
                free_board(new_data->board, m);
                free(new_data);
                continue;
            }

#ifdef NO_PARALLEL
            // In NO_PARALLEL mode, join immediately
            pthread_join(*(threads + thread_index), NULL);

#ifndef QUIET
            if (thread_id == 0) {
                printf("MAIN: T%ld joined\n", *(child_thread_ids+thread_index));
            } else {
                printf("T%ld: T%ld joined\n", thread_id, *(child_thread_ids+thread_index));
            }
#endif
#endif
            
            thread_index++;
        }
    }

#ifndef NO_PARALLEL
    // Wait for all child threads to complete
    for (int i = 0; i < possible_moves; i++) {
        if (pthread_join(*(threads + i), NULL) != 0) {
            perror("ERROR: pthread_join failed");
        }

#ifndef QUIET
        if (thread_id == 0)
            printf("MAIN: T%ld joined\n", *(child_thread_ids+i));
        else
            printf("T%ld: T%ld joined\n", thread_id, *(child_thread_ids+i));
#endif
    }
#endif
    
    free(threads);
    free(child_thread_ids);
    free_board(board, m);
    free(data);
    return NULL;
}

// Main solve function
int solve(int argc, char** argv) {
    moves = (int*)calloc(16, sizeof(int));
    if (!moves) {
        perror("calloc failed");
        return EXIT_FAILURE;
    }

    // Initialize moves
    *(moves + 0) = -2; *(moves + 1) = 1;
    *(moves + 2) = -1; *(moves + 3) = 2;
    *(moves + 4) = 1;  *(moves + 5) = 2;
    *(moves + 6) = 2;  *(moves + 7) = 1;
    *(moves + 8) = 2;  *(moves + 9) = -1;
    *(moves + 10) = 1; *(moves + 11) = -2;
    *(moves + 12) = -1; *(moves + 13) = -2;
    *(moves + 14) = -2; *(moves + 15) = -1;

    // Validate command line arguments
    if (argc != 5) {
        fprintf(stderr, "ERROR: Invalid argument(s)\nUSAGE: ./hw3.out <m> <n> <r> <c>\n");
        return EXIT_FAILURE;
    }

    int m = atoi(*(argv + 1));
    int n = atoi(*(argv + 2));
    int r = atoi(*(argv + 3));
    int c = atoi(*(argv + 4));

    if (m <= 2 || n <= 2) {
        fprintf(stderr, "ERROR: Invalid argument(s)\nUSAGE: ./hw3.out <m> <n> <r> <c>\n");
        return EXIT_FAILURE;
    }

    if (r < 0 || r >= m || c < 0 || c >= n) {
        fprintf(stderr, "ERROR: Invalid argument(s)\nUSAGE: ./hw3.out <m> <n> <r> <c>\n");
        return EXIT_FAILURE;
    }

    // Initialize output buffering
    setvbuf(stdout, NULL, _IONBF, 0);

    printf("MAIN: Solving the knight's tour problem for a %dx%d board\n", m, n);
    printf("MAIN: Starting at row %d and column %d (move #1)\n", r, c);

    // Allocate and initialize board
    int** board = allocate_board(m, n);
    if (!board) {
        perror("ERROR: calloc failed");
        return EXIT_FAILURE;
    }

    // Create main thread data
    ThreadData* data = (ThreadData*)calloc(1, sizeof(ThreadData));
    if (!data) {
        perror("ERROR: calloc failed");
        free_board(board, m);
        return EXIT_FAILURE;
    }

    data->m = m;
    data->n = n;
    data->r = r;
    data->c = c;
    data->move_num = 1;
    data->board = board;
    data->thread_id = 0; // Main thread is 0
    data->start_r = r;
    data->start_c = c;

    // Start exploration
    explore_moves(data);

    // Output final results
    printf("MAIN: Search complete; ");
    if (max_squares == m * n) {
        printf("found %d open tours and %d closed tours\n", 
               total_open_tours, total_closed_tours);
    } else {
        printf("best solution(s) visited %d squares out of %d\n", 
               max_squares, m * n);
    }

    free(moves);
    return EXIT_SUCCESS;
}