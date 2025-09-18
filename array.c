#include <stdio.h>
#include <stdlib.h>

// Node structure for Linked List
struct Node {
    int data;
    struct Node* next;
};

// ----------------- Utility Functions -----------------

// Create a new node
struct Node* createNode(int data) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->next = NULL;
    return node;
}

// Insert at end of linked list
void insertEnd(struct Node** head, int data) {
    struct Node* node = createNode(data);
    if (!(*head)) {
        *head = node;
        return;
    }
    struct Node* temp = *head;
    while (temp->next) temp = temp->next;
    temp->next = node;
}

// Copy array to linked list
struct Node* copyArrayToLinkedList(int arr[], int n) {
    struct Node* head = NULL;
    for (int i = 0; i < n; i++)
        insertEnd(&head, arr[i]);
    return head;
}

// Get tail node
struct Node* getTail(struct Node* head) {
    while (head && head->next) head = head->next;
    return head;
}

// Get length of linked list
int linkedListLength(struct Node* head) {
    int count = 0;
    while (head) {
        count++;
        head = head->next;
    }
    return count;
}

// Print array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) printf("%d ", arr[i]);
    printf("\n");
}

// Print linked list
void printLinkedList(struct Node* head) {
    while (head) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

// Copy array
void copyArray(int src[], int dest[], int size) {
    for (int i = 0; i < size; i++) dest[i] = src[i];
}

// ----------------- Array Sorting -----------------

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) {
                int tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[minIdx])
                minIdx = j;
        int tmp = arr[i];
        arr[i] = arr[minIdx];
        arr[minIdx] = tmp;
    }
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i], j = i - 1;
        while (j >= 0 && arr[j] > key)
            arr[j + 1] = arr[j--];
        arr[j + 1] = key;
    }
}

void merge(int arr[], int l, int m, int r) {
    int i, j, k, n1 = m - l + 1, n2 = r - m;
    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++) L[i] = arr[l + i];
    for (j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    i = j = 0, k = l;
    while (i < n1 && j < n2)
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    free(L); free(R);
}

void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high], i = low - 1;
    for (int j = low; j < high; j++)
        if (arr[j] < pivot) {
            int tmp = arr[++i];
            arr[i] = arr[j];
            arr[j] = tmp;
        }
    int tmp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = tmp;
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void heapify(int arr[], int n, int i) {
    int largest = i, l = 2 * i + 1, r = 2 * i + 2;
    if (l < n && arr[l] > arr[largest]) largest = l;
    if (r < n && arr[r] > arr[largest]) largest = r;
    if (largest != i) {
        int tmp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = tmp;
        heapify(arr, n, largest);
    }
}

void heapSort(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i);
    for (int i = n - 1; i > 0; i--) {
        int tmp = arr[0];
        arr[0] = arr[i];
        arr[i] = tmp;
        heapify(arr, i, 0);
    }
}

void bucketSort(int arr[], int n) {
    int max = arr[0], min = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) max = arr[i];
        if (arr[i] < min) min = arr[i];
    }
    int range = max - min + 1;
    int *count = calloc(range, sizeof(int));

    for (int i = 0; i < n; i++) count[arr[i] - min]++;
    for (int i = 0, j = 0; i < range; i++)
        while (count[i]--) arr[j++] = i + min;

    free(count);
}

// ----------------- Linked List Sorting -----------------

void bubbleSortLinkedList(struct Node* head) {
    int swapped;
    struct Node *ptr, *lptr = NULL;
    do {
        swapped = 0;
        ptr = head;
        while (ptr->next != lptr) {
            if (ptr->data > ptr->next->data) {
                int tmp = ptr->data;
                ptr->data = ptr->next->data;
                ptr->next->data = tmp;
                swapped = 1;
            }
            ptr = ptr->next;
        }
        lptr = ptr;
    } while (swapped);
}

void selectionSortLinkedList(struct Node* head) {
    for (struct Node *i = head; i && i->next; i = i->next) {
        struct Node *min = i;
        for (struct Node *j = i->next; j; j = j->next)
            if (j->data < min->data) min = j;
        if (min != i) {
            int tmp = i->data;
            i->data = min->data;
            min->data = tmp;
        }
    }
}

struct Node* insertionSortLinkedList(struct Node* head) {
    struct Node *sorted = NULL, *cur = head;
    while (cur) {
        struct Node *next = cur->next;
        if (!sorted || cur->data < sorted->data) {
            cur->next = sorted;
            sorted = cur;
        } else {
            struct Node *temp = sorted;
            while (temp->next && temp->next->data < cur->data)
                temp = temp->next;
            cur->next = temp->next;
            temp->next = cur;
        }
        cur = next;
    }
    return sorted;
}

struct Node* middleNode(struct Node* head) {
    struct Node *slow = head, *fast = head;
    while (fast->next && fast->next->next)
        slow = slow->next, fast = fast->next->next;
    return slow;
}

struct Node* mergeTwoSortedLists(struct Node* a, struct Node* b) {
    if (!a) return b;
    if (!b) return a;
    if (a->data < b->data) {
        a->next = mergeTwoSortedLists(a->next, b);
        return a;
    } else {
        b->next = mergeTwoSortedLists(a, b->next);
        return b;
    }
}

struct Node* mergeSortLinkedList(struct Node* head) {
    if (!head || !head->next) return head;
    struct Node* mid = middleNode(head);
    struct Node* second = mid->next;
    mid->next = NULL;
    return mergeTwoSortedLists(mergeSortLinkedList(head), mergeSortLinkedList(second));
}

// QuickSort, HeapSort, and BucketSort wrappers omitted here for brevity but can be included as needed.

// ----------------- Main -----------------

int main() {
    const int SIZE = 50;
    int data[SIZE] = {
        37, 23, 0, 17, 12, 72, 31, 46, 100, 88,
        3, 90, 45, 67, 11, 18, 25, 39, 41, 20,
        38, 50, 60, 10, 5, 9, 27, 81, 70, 6,
        1, 24, 53, 19, 26, 33, 66, 30, 15, 8,
        55, 63, 92, 85, 13, 36, 48, 64, 78, 2
    };

    int arr[SIZE];
    struct Node *head;

    printf("Original array:\n");
    printArray(data, SIZE);

    copyArray(data, arr, SIZE); bubbleSort(arr, SIZE); printf("\nBubble Sort (Array):\n"); printArray(arr, SIZE);
    copyArray(data, arr, SIZE); selectionSort(arr, SIZE); printf("\nSelection Sort (Array):\n"); printArray(arr, SIZE);
    copyArray(data, arr, SIZE); insertionSort(arr, SIZE); printf("\nInsertion Sort (Array):\n"); printArray(arr, SIZE);
    copyArray(data, arr, SIZE); mergeSort(arr, 0, SIZE - 1); printf("\nMerge Sort (Array):\n"); printArray(arr, SIZE);
    copyArray(data, arr, SIZE); quickSort(arr, 0, SIZE - 1); printf("\nQuick Sort (Array):\n"); printArray(arr, SIZE);
    copyArray(data, arr, SIZE); heapSort(arr, SIZE); printf("\nHeap Sort (Array):\n"); printArray(arr, SIZE);
    copyArray(data, arr, SIZE); bucketSort(arr, SIZE); printf("\nBucket Sort (Array):\n"); printArray(arr, SIZE);

    head = copyArrayToLinkedList(data, SIZE); bubbleSortLinkedList(head); printf("\nBubble Sort (Linked List):\n"); printLinkedList(head);
    head = copyArrayToLinkedList(data, SIZE); selectionSortLinkedList(head); printf("\nSelection Sort (Linked List):\n"); printLinkedList(head);
    head = copyArrayToLinkedList(data, SIZE); head = insertionSortLinkedList(head); printf("\nInsertion Sort (Linked List):\n"); printLinkedList(head);
    head = copyArrayToLinkedList(data, SIZE); head = mergeSortLinkedList(head); printf("\nMerge Sort (Linked List):\n"); printLinkedList(head);

    return 0;
}

