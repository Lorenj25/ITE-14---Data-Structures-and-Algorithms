#include <stdio.h>
#include <string.h>

int main() {
    char str[100];
    int frequency[256] = {0};  // Array to store frequency of each character

    // Step 2: Input the string
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);  // Read the input string

    // Step 3: Count the frequency of each character
    for (int i = 0; i < strlen(str); i++) {
        frequency[(int)str[i]]++;  // Increment the count for the character
    }

    // Step 4: Display the frequency counts for each character
    printf("\nCharacter Frequency Count:\n");
    for (int i = 0; i < 256; i++) {
        if (frequency[i] > 0) {
            printf("Character: '%c' Frequency: %d\n", i, frequency[i]);
        }
    }

    return 0;
}
