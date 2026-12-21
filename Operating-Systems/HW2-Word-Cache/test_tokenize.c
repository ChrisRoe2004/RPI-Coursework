#include <stdio.h>
#include "hw1.h"

// Function to print the modified string with '\0' where delimiters were
void print_string_with_nulls(char *str) {
    while (*str) {
        if (*str == '\0') {
            printf("\\0");
        } else {
            printf("%c", *str);
        }
        str++;
    }
}

int main() {
    // Test Case: Input string
    char test_string[] = "RPI) is a private research university in Troy, New York, United Sta";

    printf("Original String with \\0:\n");
    
    // Tokenize the input string
    char **words = tokenize(test_string);

    if (words) {
        // Now print the modified string with '\0' explicitly shown
        print_string_with_nulls(test_string);  // Print the modified string with null characters as \0
        printf("\n");

        // Free the dynamically allocated memory for the words array
        free(words);
    } else {
        printf("Error: Tokenization failed.\n");
    }

    return 0;
}
