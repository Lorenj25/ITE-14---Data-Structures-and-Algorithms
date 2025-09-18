#include <stdio.h>
#include <stdlib.h>

#define SIZE 50

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

void copyArray(int src[], int dest[], int n) {
    for (int i = 0; i < n; i++)
        dest[i] = src[i];
}

// Bubble Sort
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-i-1; j++)
            if (arr[j] > arr[j+1]) {
                int t = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = t;
            }
}

// Selection Sort
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        int minIdx = i;
        for (int j = i+1; j < n; j++)
            if (arr[j] < arr[minIdx])
                minIdx = j;
        int t = arr[i];
        arr[i] = arr[minIdx];
        arr[minIdx] = t;
    }
}

// Insertion Sort
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i], j = i - 1;
        while (j >= 0 && arr[j] > key)
            arr[j + 1] = arr[j--];
        arr[j + 1] = key;
    }
}

// Merge Sort
void merge(int arr[], int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1, n2 = r - m;
    int L[SIZE], R[SIZE];

    for (i = 0; i < n1; i++) L[i] = arr[l + i];
    for (j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    i = j = 0, k = l;
    while (i < n1 && j < n2)
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// Quick Sort
int partition(int arr[], int low, int high) {
    int pivot = arr[high], i = low - 1, temp;
    for (int j = low; j < high; j++)
        if (arr[j] < pivot)
            temp = arr[++i], arr[i] = arr[j], arr[j] = temp;
    temp = arr[i+1], arr[i+1] = arr[high], arr[high] = temp;
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

// Heap Sort
void heapify(int arr[], int n, int i) {
    int largest = i, l = 2*i+1, r = 2*i+2;
    if (l < n && arr[l] > arr[largest]) largest = l;
    if (r < n && arr[r] > arr[largest]) largest = r;
    if (largest != i) {
        int t = arr[i];
        arr[i] = arr[largest];
        arr[largest] = t;
        heapify(arr, n, largest);
    }
}

void heapSort(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);
    for (int i = n - 1; i >= 0; i--) {
        int t = arr[0];
        arr[0] = arr[i];
        arr[i] = t;
        heapify(arr, i, 0);
    }
}

// Bucket Sort
void bucketSort(int arr[], int n) {
    int buckets[10][SIZE], bucketCount[10] = {0};
    for (int i = 0; i < n; i++) {
        int bi = arr[i] / 10;
        buckets[bi][bucketCount[bi]++] = arr[i];
    }
    for (int i = 0; i < 10; i++)
        insertionSort(buckets[i], bucketCount[i]);

    int idx = 0;
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < bucketCount[i]; j++)
            arr[idx++] = buckets[i][j];
}

// Main
int main() {
    int data[SIZE] = {
        37, 23, 0, 17, 12, 72, 31, 46, 100, 88,
        3, 90, 45, 67, 11, 18, 25, 39, 41, 20,
        38, 50, 60, 10, 5, 9, 27, 81, 70, 6,
        1, 24, 53, 19, 26, 33, 66, 30, 15, 8,
        55, 63, 92, 85, 13, 36, 48, 64, 78, 2
    };
    int arr[SIZE];

    printf("Original array:\n");
    printArray(data, SIZE);

    copyArray(data, arr, SIZE);
    bubbleSort(arr, SIZE);
    printf("\nBubble Sort:\n");
    printArray(arr, SIZE);

    copyArray(data, arr, SIZE);
    selectionSort(arr, SIZE);
    printf("\nSelection Sort:\n");
    printArray(arr, SIZE);

    copyArray(data, arr, SIZE);
    insertionSort(arr, SIZE);
    printf("\nInsertion Sort:\n");
    printArray(arr, SIZE);

    copyArray(data, arr, SIZE);
    mergeSort(arr, 0, SIZE - 1);
    printf("\nMerge Sort:\n");
    printArray(arr, SIZE);

    copyArray(data, arr, SIZE);
    quickSort(arr, 0, SIZE - 1);
    printf("\nQuick Sort:\n");
    printArray(arr, SIZE);

    copyArray(data, arr, SIZE);
    heapSort(arr, SIZE);
    printf("\nHeap Sort:\n");
    printArray(arr, SIZE);

    copyArray(data, arr, SIZE);
    bucketSort(arr, SIZE);
    printf("\nBucket Sort:\n");
    printArray(arr, SIZE);

    return 0;
}

