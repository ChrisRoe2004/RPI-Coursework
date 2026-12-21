#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <fcntl.h>
#include <unistd.h>
#include "hw1.h"

// Hash function
int hash(const char *word, int cache_size) {
    int sum = 0;
    while (*word) {
        sum += tolower(*word);
        word++;
    }
    return sum % cache_size;
}

// Main function
int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <cache_size> <file1>\n", *(argv + 0));
        return EXIT_FAILURE;
    }

    int cache_size = atoi(*(argv + 1));
    if (cache_size <= 0) {
        fprintf(stderr, "Invalid cache size: %s\n", *(argv + 1));
        return EXIT_FAILURE;
    }

    // Create cache
    char **cache = (char **)calloc(cache_size, sizeof(char *));
    if (!cache) {
        perror("calloc");
        return EXIT_FAILURE;
    }

    for (int i = 2; i < argc; i++) {
        int fd = open(*(argv + i), O_RDONLY);
        if (fd < 0) {
            perror("open");
            continue;
        }

        // Dynamically allocate buffer
        char *buffer = (char *)malloc(1024 * sizeof(char));
        if (!buffer) {
            perror("malloc");
            close(fd);
            continue;
        }

        ssize_t bytes_read;
        while ((bytes_read = read(fd, buffer, 1024 - 1)) > 0) {
            *(buffer + bytes_read) = '\0'; // Null-terminate the string
            char **words = tokenize(buffer);
            if (!words) continue;

            for (char **word = words; *word; word++) {
                char *lowercase = strdup(*word);
                for (char *p = lowercase; *p; p++) *p = tolower(*p);

                int index = hash(lowercase, cache_size);
                if (*(cache + index)) {
    // Cache slot is not empty, check the length of the existing word
    if (strcmp(*(cache + index), lowercase) == 0) {
        // Word already exists in the cache, no operation needed (nop)
        printf("Word \"%s\" ==> %d (nop)\n", *word, index);
        free(lowercase); // Free the duplicate lowercase string
    } else {
        // Word differs from the cached word, check if the size is the same
        if (strlen(*(cache + index)) == strlen(lowercase)) {
            // Size is the same, no need to realloc
            printf("Word \"%s\" ==> %d (nop)\n", *word, index);
            free(lowercase); // Free the duplicate lowercase string
        } else {
            // Word size differs, realloc needed
            printf("Word \"%s\" ==> %d (realloc)\n", *word, index);
            free(*(cache + index)); // Free the old word
            *(cache + index) = lowercase; // Update with the new word
        }
    }
} else {
    // Cache slot is empty, allocate new memory for the word
    printf("Word \"%s\" ==> %d (calloc)\n", *word, index);
    *(cache + index) = lowercase; // Store the new word
}

            }
            free(words);
        }

        // Free dynamically allocated buffer
        free(buffer);

        close(fd);
    }

    // Print cache
    printf("\nCache:\n");
    for (int i = 0; i < cache_size; i++) {
        if (*(cache + i)) {
            printf("%c%d%c ==> \"%s\"\n", 91, i, 93, *(cache + i)); // Using numbers for brackets (ASCII codes)
            free(*(cache + i));
        }
    }
    free(cache);

    return EXIT_SUCCESS;
}
