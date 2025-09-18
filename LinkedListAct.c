#include <stdio.h>
#include <stdlib.h>

// Node structure
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// Function to create a new node
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Function to print the linked list
void printList(Node* head) {
    Node* current = head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

// 1. Insertion of 6 between 9 and 10
void insertAfter(Node* prevNode, int data) {
    if (prevNode == NULL) {
        printf("Previous node cannot be NULL\n");
        return;
    }
    Node* newNode = createNode(data);
    newNode->next = prevNode->next;
    prevNode->next = newNode;
}

// 2. Deletion of 9
void deleteNode(Node** head_ref, int key) {
    Node* temp = *head_ref, *prev;
    if (temp != NULL && temp->data == key) {
        *head_ref = temp->next; // Changed head
        free(temp);             // Free old head
        return;
    }
    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) return; // Key not present
    prev->next = temp->next;
    free(temp);
}

// 3. Insertion of 4 before 5
void insertBefore(Node** head_ref, int data, int key) {
    Node* newNode = createNode(data);
    if (*head_ref == NULL) {
        *head_ref = newNode;
        return;
    }
    if ((*head_ref)->data == key) {
        newNode->next = *head_ref;
        *head_ref = newNode;
        return;
    }
    Node* temp = *head_ref;
    while (temp->next != NULL && temp->next->data != key) {
        temp = temp->next;
    }
    if (temp->next == NULL) {
        printf("Node with key %d not found.\n", key);
        free(newNode);
        return;
    }
    newNode->next = temp->next;
    temp->next = newNode;
}

int main() {
    // Creating the initial linked list: 5 -> 9 -> 10
    Node* head = createNode(5);
    head->next = createNode(9);
    head->next->next = createNode(10);

    printf("Original list: ");
    printList(head);

    // 1. Insert 6 between 9 and 10
    insertAfter(head->next, 6); // Insert 6 after 9
    printf("After inserting 6: ");
    printList(head);

    // 2. Delete 9
    deleteNode(&head, 9);
    printf("After deleting 9: ");
    printList(head);

    // 3. Insert 4 before 5
    insertBefore(&head, 4, 5);
    printf("After inserting 4 before 5: ");
    printList(head);

    // Free memory (important to prevent memory leaks)
    Node* current = head;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
    return 0;
}
