#ifndef HW1_H
#define HW1_H

#include <stdlib.h>
#include <ctype.h>

char **tokenize(char *string) {
    if (string == NULL) {
        return NULL;
    }

    size_t capacity = 10; // Initial capacity for the array of pointers
    char **tokens = (char **)calloc(capacity, sizeof(char *));
    if (tokens == NULL) {
        return NULL; // Memory allocation failure
    }

    size_t token_count = 0;
    char *current = string;

    while (*current) {
        // Skip non-alpha characters
        while (*current && !isalpha(*current)) {
            current++;
        }

        // Start of a potential word
        char *start = current;

        // Find the end of the word (at least 2 alpha characters)
        size_t alpha_count = 0;
        while (*current && isalpha(*current)) {
            current++;
            alpha_count++;
        }

        if (alpha_count >= 2) { // Valid word found
            if (token_count + 1 >= capacity) {
                // Reallocate memory for more tokens
                capacity *= 2;
                char **new_tokens = (char **)realloc(tokens, capacity * sizeof(char *));
                if (new_tokens == NULL) {
                    free(tokens);
                    return NULL; // Memory allocation failure
                }
                tokens = new_tokens;
            }

            *(tokens + token_count) = start; // Store the start of the word
            token_count++;
            *current = '\0';              // Null-terminate the word
            current++;                     // Move past the '\0'
        }
    }

    *(tokens + token_count) = NULL; // Null-terminate the array of tokens
    return tokens;
}

#endif
