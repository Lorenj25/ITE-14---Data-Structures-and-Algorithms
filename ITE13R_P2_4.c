#include <stdio.h>
#include <stdlib.h>

// Recursive function to calculate the nth Fibonacci number
int fibonacci(int n) {
    if (n == 0) {
        return 0;  // Base case: Fibonacci(0) = 0
    } else if (n == 1) {
        return 1;  // Base case: Fibonacci(1) = 1
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);  // Recursive case
    }
}

int main() {
    int n;

    // Step 2: Input the number of terms
    printf("Enter the number of terms for the Fibonacci sequence: ");
    scanf("%d", &n);

    // Step 3: Dynamically allocate memory for the Fibonacci sequence
    int *fib = (int *)malloc(n * sizeof(int));
    if (fib == NULL) {
        printf("Memory allocation failed!\n");
        return 1;  // Exit if memory allocation fails
    }

    // Step 5: Fill the array with Fibonacci numbers using the recursive function
    for (int i = 0; i < n; i++) {
        fib[i] = fibonacci(i);
    }

    // Step 6: Print the Fibonacci sequence
    printf("Fibonacci sequence up to %d terms: ", n);
    for (int i = 0; i < n; i++) {
        printf("%d ", fib[i]);
    }
    printf("\n");

    // Step 7: Free the dynamically allocated memory
    free(fib);

    return 0;
}
