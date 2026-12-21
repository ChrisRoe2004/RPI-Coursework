#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>




// Function prototypes
void knightTour(int *moves, int x, int y, int **board, int m, int n, int r, int c, int moveCount, int totalMoves, int *bestSolution, int *openTours, int *closedTours);
int validMove(int **board, int m, int n, int r, int c);
void freeBoard(int **board, int m);


int main(int argc, char **argv) {

    

    setvbuf( stdout, NULL, _IONBF, 0 );

    int *moves = (int *) calloc(16, sizeof(int));

    if (moves == NULL) {
        perror("calloc failed");
        return EXIT_FAILURE;
    }

    *(moves + 0 * 2 + 0) = -2;   *(moves + 0 * 2 + 1) = 1;
    *(moves + 1 * 2 + 0) = -1;   *(moves + 1 * 2 + 1) =2;
    *(moves + 2 * 2 + 0) = 1;  *(moves + 2 * 2 + 1) = 2;
    *(moves + 3 * 2 + 0) = 2;  *(moves + 3 * 2 + 1) = 1;
    *(moves + 4 * 2 + 0) = 2;   *(moves + 4 * 2 + 1) = -1;
    *(moves + 5 * 2 + 0) = 1;   *(moves + 5 * 2 + 1) = -2;
    *(moves + 6 * 2 + 0) = -1;  *(moves + 6 * 2 + 1) = -2;
    *(moves + 7 * 2 + 0) = -2;  *(moves + 7 * 2 + 1) = -1;

    if (argc != 5) {
        fprintf(stderr, "ERROR: Invalid argument(s)\nUSAGE: ./hw2.out <m> <n> <r> <c>\n");
        free(moves);
        return EXIT_FAILURE;
    }

    int m = atoi(*(argv+1));
    int n = atoi(*(argv+2));
    int r = atoi(*(argv+3));
    int c = atoi(*(argv+4));

    // Validate input
    if (m <= 2 || n <= 2 || r < 0 || r >= m || c < 0 || c >= n) {
        fprintf(stderr, "ERROR: Invalid argument(s)\nUSAGE: ./hw2.out <m> <n> <r> <c>\n"); 
        free(moves);
        return EXIT_FAILURE;
    }

    // Create board
    int **board = calloc(m, sizeof(int *));
    if (board == NULL) {
        perror("calloc failed");
        free(moves); // Free moves if board allocation fails
        return EXIT_FAILURE;
    }
    for (int i = 0; i < m; i++) {
        *(board + i) = calloc(n, sizeof(int));
        if (*(board + i) == NULL) {
            perror("calloc failed");
            freeBoard(board, i); // Free previously allocated rows
            free(moves);
            return EXIT_FAILURE;
        }
    }

    printf("PID %d: Solving the knight's tour problem for a %dx%d board\n", getpid(), m, n);
    printf("PID %d: Starting at row %d and column %d (move #1)\n", getpid(), r, c);

    // Create shared memory for tracking tours
    int shmid = shmget(IPC_PRIVATE, sizeof(int) * 3, IPC_CREAT | 0666);
    if (shmid < 0) {
        perror("shmget failed");
        freeBoard(board, m); // Free board before exiting
        free(moves);
        return EXIT_FAILURE;
    }

    int *shmData = shmat(shmid, NULL, 0);
    if (shmData == (int *) -1) {
        perror("shmat failed");
        freeBoard(board, m); // Free board before exiting
        free(moves);
        return EXIT_FAILURE;
    }

    // Initialize shared memory for tours
    int *bestSolution = &*(shmData + 0);
    int *openTours = &*(shmData + 1);
    int *closedTours = &*(shmData + 2);
    
    *bestSolution = 1;  // Track the best solution found
    *openTours = 0;
    *closedTours = 0;

    knightTour(moves, c, r, board, m, n, r, c, 1, m * n, bestSolution, openTours, closedTours);


    if (*openTours == 0 && *closedTours == 0) {
        printf("PID %d: Search complete; best solution(s) visited %d squares out of %d\n", getpid(), *bestSolution, m * n);
    }
    else {
        // Print final result only from parent process
        printf("PID %d: Search complete; found %d open tours and %d closed tours\n", getpid(), *openTours, *closedTours);
    }

    // Detach and remove shared memory
    shmdt(shmData);
    shmctl(shmid, IPC_RMID, NULL);

    freeBoard(board, m); // Free the board
    free(moves);
    
    return EXIT_SUCCESS;
}

void knightTour(int *moves, int x, int y, int **board, int m, int n, int r, int c, int moveCount, int totalMoves, int *bestSolution, int *openTours, int *closedTours) {
    // Mark the current position as visited
    *(*(board + r) + c) = moveCount;

    int *moveIndices = calloc(8, sizeof(int)); // Store valid move indices

    // Update best solution found
    if (moveCount > *bestSolution) {
        *bestSolution = moveCount;
    }

    // Check if the tour is complete
    if (moveCount == totalMoves) {
        // Only print when the process finds the solution and terminates
        #ifndef QUIET
            printf("PID %d: Found an open knight's tour; notifying top-level parent\n", getpid());
        #endif
        (*openTours)++;  // Increment the open tours count
        free(moves);
        freeBoard(board, m);
        free(moveIndices);
        exit(0);  // Exiting child process upon finding the solution
    }

    // Count valid moves
    int validMoveCount = 0;
    
    if (moveIndices == NULL) {
        perror("calloc failed");
        free(moves);
        freeBoard(board, m);
        exit(EXIT_FAILURE); // Child exits on error
    }
    for (int i = 0; i < 8; i++) {
        int newRow = r + *(moves + i * 2 + 0);
        int newCol = c + *(moves + i * 2 + 1);
        if (validMove(board, m, n, newRow, newCol)) {
            *(moveIndices + validMoveCount++) = i;
        }
    }

    // If there's only one valid move, just proceed without forking
    if (validMoveCount == 1) {
        int moveIndex = *(moveIndices + 0);
        int newRow = r + *(moves + moveIndex * 2 + 0);
        int newCol = c + *(moves + moveIndex * 2 + 1);
        free(moveIndices); // Free moveIndices before the recursive call
        knightTour(moves, x, y, board, m, n, newRow, newCol, moveCount + 1, totalMoves, bestSolution, openTours, closedTours);
    } else {
        if (validMoveCount == 0) {
            // Dead end if there are no valid moves
            #ifndef QUIET
                printf("PID %d: Dead end at move #%d\n", getpid(), moveCount);
            #endif
            if (moveCount == totalMoves) {
                (*closedTours)++;  // Increment closed tours count for dead end
            }
            free(moveIndices);
            return;
        }

        // Sort valid moves to ensure that we always explore moves in the correct order
        for (int i = 0; i < validMoveCount - 1; i++) {
            for (int j = i + 1; j < validMoveCount; j++) {
                if (*(moveIndices + i) > *(moveIndices + j)) {
                    int temp = *(moveIndices + i);
                    *(moveIndices + i) = *(moveIndices + j);
                    *(moveIndices + j) = temp;
                }
            }
        }

        // Fork processes only if there are multiple valid moves
        #ifndef QUIET
            printf("PID %d: %d possible moves after move #%d; creating %d child processes...\n", getpid(), validMoveCount, moveCount, validMoveCount);
        #endif
        for (int i = 0; i < validMoveCount; i++) {
            int moveIndex = *(moveIndices + i);
            int newRow = r + *(moves + moveIndex * 2 + 0);
            int newCol = c + *(moves + moveIndex * 2 + 1);

            pid_t pid = fork();
            if (pid == 0) {
                free(moveIndices); // Free moveIndices before the recursive call
                // Child process: recursively explore this move
                knightTour(moves, x, y, board, m, n, newRow, newCol, moveCount + 1, totalMoves, bestSolution, openTours, closedTours);
                free(moves);
                freeBoard(board, m);
                exit(0);  // Exit child process after completion
            } else if (pid > 0) {
                // Parent process waits for all child processes to finish before continuing
                wait(NULL);
            } else if (pid < 0) {
                // Forking failed
                fprintf(stderr, "ERROR: Forking failed\n");
                free(moveIndices);
                free(moves);
                freeBoard(board, m);
                exit(EXIT_FAILURE);
            }
        }
        free(moveIndices); // Free moveIndices after all child processes finish
    }

    // Unmark the current position before backtracking
    *(*(board + r) + c) = 0;
}

int validMove(int **board, int m, int n, int r, int c) {
    return (r >= 0 && r < m && c >= 0 && c < n && *(*(board + r) + c) == 0);
}
void freeBoard(int **board, int m) {
    for (int i = 0; i < m; i++) {
        free(*(board + i)); // Free each row
    }
    free(board); // Free the board itself
}

