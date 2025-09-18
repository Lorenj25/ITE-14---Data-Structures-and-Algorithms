#include <stdio.h>

int main() {
    // Declare three variables to store the user input
    float num1, num2, num3, average;

    // Prompt the user to input three numbers
    printf("Enter the first number: ");
    scanf("%f", &num1);

    printf("Enter the second number: ");
    scanf("%f", &num2);

    printf("Enter the third number: ");
    scanf("%f", &num3);

    // Calculate the average of the three numbers
    average = (num1 + num2 + num3) / 3;

    // Display the appropriate message based on the average
    if (average >= 90) {
        printf("Excellent\n");
    } else if (average >= 75 && average < 90) {
        printf("Good\n");
    } else {
        printf("Fail\n");
    }

    return 0;
}
