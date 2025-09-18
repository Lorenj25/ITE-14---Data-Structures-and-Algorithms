//Buslon,Loren Joe Alysa C.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>


typedef struct Node {
    char name[50];
    struct Node* next;
} Node;

typedef struct {
    Node* front;
    Node* rear;
} Queue;


typedef struct {
    Node* top;
} Stack;


Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    if (queue) {
        queue->front = queue->rear = NULL;
    }
    return queue;
}

Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    if (stack) {
        stack->top = NULL;
    }
    return stack;
}

void enqueue(Queue* queue, char* name) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode) {
        strcpy(newNode->name, name);
        newNode->next = NULL;
        if (queue->rear == NULL) {
            queue->front = queue->rear = newNode;
        } else {
            queue->rear->next = newNode;
            queue->rear = newNode;
        }
    }
}

char* dequeue(Queue* queue) {
    if (queue->front == NULL) {
        return NULL;
    }
    Node* temp = queue->front;
    char* name = strdup(temp->name);
    queue->front = queue->front->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    free(temp);
    return name;
}

bool isQueueEmpty(Queue* queue) {
    return queue->front == NULL;
}

void freeQueue(Queue* queue) {
    while (!isQueueEmpty(queue)) {
        free(dequeue(queue));
    }
    free(queue);
}
void push(Stack* stack, char* name) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode) {
        strcpy(newNode->name, name);
        newNode->next = stack->top;
        stack->top = newNode;
    }
}

char* pop(Stack* stack) {
    if (stack->top == NULL) {
        return NULL;
    }
    Node* temp = stack->top;
    char* name = strdup(temp->name);
    stack->top = stack->top->next;
    free(temp);
    return name;
}

bool isStackEmpty(Stack* stack) {
    return stack->top == NULL;
}

void freeStack(Stack* stack) {
    while (!isStackEmpty(stack)) {
        free(pop(stack));
    }
    free(stack);
}

// CorruptQueue structure
typedef struct {
    Queue* regularQueue;
    Stack* vipStack;
    bool supervisorPresent;
} CorruptQueue;

CorruptQueue* createCorruptQueue() {
    CorruptQueue* cq = (CorruptQueue*)malloc(sizeof(CorruptQueue));
    if (cq) {
        cq->regularQueue = createQueue();
        cq->vipStack = createStack();
        cq->supervisorPresent = false;
    }
    return cq;
}

void processLine(CorruptQueue* cq, char* line) {
    char command[20], name[50], type[20];
    if (sscanf(line, "%[^,],%[^,],%s", command, name, type) == 3) {
        if (strcmp(command, "lineup") == 0) {
            if (cq->supervisorPresent) {
                enqueue(cq->regularQueue, name);
                printf("Client %s lines up at RegularQueue\n", name);
            } else {
                // Convert type to lowercase for comparison
                for (int i = 0; type[i]; i++) {
                    type[i] = tolower(type[i]);
                }

                if (strcmp(type, "vip") == 0) {
                    push(cq->vipStack, name);
                    printf("VIP client %s lines up at VIPStack\n", name);
                } else {
                    enqueue(cq->regularQueue, name);
                    printf("Regular client %s lines up at RegularQueue\n", name);
                }
            }
        }
    } else if (sscanf(line, "%s", command) == 1) {
        if (strcmp(command, "serve") == 0) {
            char* servedName = NULL;
            if (!isStackEmpty(cq->vipStack)) {
                servedName = pop(cq->vipStack);
                printf("Now serving %s from VIPStack\n", servedName);
            } else if (!isQueueEmpty(cq->regularQueue)) {
                servedName = dequeue(cq->regularQueue);
                printf("Now serving %s from RegularQueue\n", servedName);
            } else {
                printf("No one to serve!\n");
            }
            if (servedName) {
                if (isQueueEmpty(cq->regularQueue) && isStackEmpty(cq->vipStack)) {
                    printf("Both queues are empty now.\n");
                }
                free(servedName);
            }
        } else if (strcmp(command, "arrive") == 0) {
            cq->supervisorPresent = true;
            printf("Supervisor present\n");
            while (!isStackEmpty(cq->vipStack)) {
                enqueue(cq->regularQueue, pop(cq->vipStack));
            }
        } else if (strcmp(command, "leave") == 0) {
            cq->supervisorPresent = false;
            printf("Supervisor not here\n");
        }
    }
}


void saveStateToFile(CorruptQueue* cq, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Failed to open file for writing.\n");
        return;
    }

    fprintf(file, "Supervisor: %s\n\n", cq->supervisorPresent ? "Present" : "Not Present");

    fprintf(file, "VIP Stack (Top to Bottom):\n");
    Node* temp = cq->vipStack->top;
    while (temp) {
        fprintf(file, "%s\n", temp->name);
        temp = temp->next;
    }

    fprintf(file, "\nRegular Queue (Front to Rear):\n");
    temp = cq->regularQueue->front;
    while (temp) {
        fprintf(file, "%s\n", temp->name);
        temp = temp->next;
    }

    fclose(file);
    printf("State saved to %s\n", filename);
}

void freeCorruptQueue(CorruptQueue* cq) {
    freeQueue(cq->regularQueue);
    freeStack(cq->vipStack);
    free(cq);
}

int main() {
    CorruptQueue* cq = createCorruptQueue();
    char line[100];
    printf("Enter commands (type 'exit' to quit or 'save' to save the current state):\n");
    while (1) {
        printf("> ");
        fgets(line, sizeof(line), stdin);
        line[strcspn(line, "\n")] = 0;

        if (strcmp(line, "exit") == 0) {
            saveStateToFile(cq, "office_state.txt");
            break;
        } else if (strcmp(line, "save") == 0) {
            saveStateToFile(cq, "office_state.txt");
        } else {
            processLine(cq, line);
        }
    }
    freeCorruptQueue(cq);
    return 0;
}
