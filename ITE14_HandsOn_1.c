#include <stdio.h>

int main() {
    int n;


    printf("Enter the number of floating-point numbers: ");
    scanf("%d", &n);


    float arr[n];


    printf("Enter %d floating-point numbers:\n", n);
    for (int i = 0; i < n; ++i) {
        scanf("%f", &arr[i]);
    }


    float *ptr = arr;


    float sum = 0.0f, average;


    for (int i = 0; i < n; ++i) {
        sum += *(ptr + i);
    }


    average = sum / n;


    printf("Sum: %.2f\n", sum);
    printf("Average: %.2f\n", average);

    return 0;
}
