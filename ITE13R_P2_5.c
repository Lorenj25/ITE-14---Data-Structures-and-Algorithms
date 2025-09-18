#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check if a string is a palindrome
int isPalindrome(char str[]) {
    int start = 0;
    int end = strlen(str) - 1;

    // Convert the string to lowercase for case-insensitive comparison
    while (start < end) {
        // Skip non-alphanumeric characters
        if (!isalnum(str[start])) {
            start++;
        } else if (!isalnum(str[end])) {
            end--;
        } else {
            // Compare characters at the start and end
            if (tolower(str[start]) != tolower(str[end])) {
                return 0; // Not a palindrome
            }
            start++;
            end--;
        }
    }
    return 1; // It's a palindrome
}

int main() {
    FILE *inputFile, *outputFile;
    char line[256];
    int palindromeCount = 0;

    // Step 2: Open and read the input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file!\n");
        return 1;
    }

    // Step 4: Process each string in the input file
    while (fgets(line, sizeof(line), inputFile)) {
        // Remove the newline character if it exists
        line[strcspn(line, "\n")] = '\0';

        // Check if the string is a palindrome
        if (isPalindrome(line)) {
            palindromeCount++;
        }
    }

    // Step 5: Write the palindrome count to the output file
    outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        printf("Error opening output file!\n");
        fclose(inputFile);
        return 1;
    }

    fprintf(outputFile, "Number of palindromes: %d\n", palindromeCount);

    // Step 6: Close the files
    fclose(inputFile);
    fclose(outputFile);

    return 0;
}
