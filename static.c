#include <stdio.h>
#include <stdlib.h>

// Function to merge two sorted subarrays
void mergeArray(int arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    // Create temporary arrays
    int L[n1], R[n2];

    // Copy data to temporary arrays L[] and R[]
    for (int i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    // Merge the temporary arrays back into arr[l..r]
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Copy the remaining elements of L[], if there are any
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copy the remaining elements of R[], if there are any
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// Main function for Merge Sort (Array)
void mergeSortArray(int arr[], int l, int r) {
    if (l < r) {
        // Find the middle point
        int m = l + (r - l) / 2;

        // Recursively sort the first and second halves
        mergeSortArray(arr, l, m);
        mergeSortArray(arr, m + 1, r);

        // Merge the sorted halves
        mergeArray(arr, l, m, r);
    }
}

// Function to print an array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[] = {12, 11, 13, 5, 6, 7, 4, 2, 1, 15, 20, 3, 9, 8, 17, 16, 14, 10, 19, 18,
                   25, 22, 28, 21, 23, 24, 27, 26, 30, 29, 35, 32, 38, 31, 33, 34, 37, 36, 40, 39,
                   45, 42, 48, 41, 43, 44, 47, 46, 50, 49}; // Example unsorted array of 50 elements
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    printArray(arr, n);

    mergeSortArray(arr, 0, n - 1);

    printf("Sorted array using Merge Sort (Array): ");
    printArray(arr, n);

    return 0;
}
