#include <stdio.h>
#include <math.h>

// Recursive function to check if a number is prime
int isPrime(int num, int divisor) {
    // Base case: If divisor reaches or exceeds the number
    if (divisor >= num) {
        return 1; // True, number is prime
    }

    // If num is divisible by divisor, it's not prime
    if (num % divisor == 0) {
        return 0; // False, number is not prime
    }

    // Recursive case: Check the next divisor
    return isPrime(num, divisor + 1);
}

int main() {
    int n, i;

    // Input the value of n
    printf("Enter a number n: ");
    scanf("%d", &n);

    // Array to store the prime numbers
    int primes[n]; // Maximum possible primes are less than n
    int primeCount = 0;

    // Loop through numbers from 2 to n-1
    for (i = 2; i < n; i++) {
        // Use the recursive function to check if the number is prime
        if (isPrime(i, 2)) {
            primes[primeCount] = i;  // Store the prime number
            primeCount++;  // Increment the count of primes
        }
    }

    // Display the prime numbers
    printf("Prime numbers less than %d are: ", n);
    for (i = 0; i < primeCount; i++) {
        printf("%d ", primes[i]);
    }
    printf("\n");

    return 0;
}
