#include <stdio.h>

int main() {
    int size, i, target, foundIndex = -1, countExceed = 0;

    // Input the size of the array
    printf("Enter the size of the array: ");
    scanf("%d", &size);

    int arr[size];

    // Input the elements of the array
    printf("Enter the elements of the array:\n");
    for (i = 0; i < size; i++) {
        scanf("%d", &arr[i]);
    }

    // Input the target number to search for
    printf("Enter the number to search for: ");
    scanf("%d", &target);

    // Search through the array and count how many elements exceed the target
    for (i = 0; i < size; i++) {
        if (arr[i] == target) {
            foundIndex = i;  // Store the index if found
            break;  // Exit loop once the target is found
        }
        if (arr[i] > target) {
            countExceed++;  // Count elements greater than target
        }
    }

    // Output the result for target search
    if (foundIndex != -1) {
        printf("Found at index: %d\n", foundIndex);
    } else {
        printf("Not Found\n");
    }

    // Output the count of elements greater than target
    printf("Number of elements greater than %d: %d\n", target, countExceed);

    return 0;
}
