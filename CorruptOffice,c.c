#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Node structure
typedef struct Node {
    char name[100];
    struct Node *next;
} Node;

// Queue for regular clients
typedef struct {
    Node *front, *rear;
} RegularQueue;

void initQueue(RegularQueue *q) {
    q->front = q->rear = NULL;
}

bool isQueueEmpty(RegularQueue *q) {
    return q->front == NULL;
}

void enqueue(RegularQueue *q, const char *name) {
    Node *temp = (Node *)malloc(sizeof(Node));
    strcpy(temp->name, name);
    temp->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = temp;
    } else {
        q->rear->next = temp;
        q->rear = temp;
    }
}

char *dequeue(RegularQueue *q) {
    if (isQueueEmpty(q)) return NULL;
    Node *temp = q->front;
    char *name = strdup(temp->name);
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    free(temp);
    return name;
}

// Stack for VIP clients
typedef struct {
    Node *top;
} VIPStack;

void initStack(VIPStack *s) {
    s->top = NULL;
}

bool isStackEmpty(VIPStack *s) {
    return s->top == NULL;
}

void push(VIPStack *s, const char *name) {
    Node *temp = (Node *)malloc(sizeof(Node));
    strcpy(temp->name, name);
    temp->next = s->top;
    s->top = temp;
}

char *pop(VIPStack *s) {
    if (isStackEmpty(s)) return NULL;
    Node *temp = s->top;
    char *name = strdup(temp->name);
    s->top = s->top->next;
    free(temp);
    return name;
}

// CorruptQueue class
typedef struct {
    RegularQueue rq;
    VIPStack vs;
    bool supervisorPresent;
} CorruptQueue;

void initCorruptQueue(CorruptQueue *cq) {
    initQueue(&cq->rq);
    initStack(&cq->vs);
    cq->supervisorPresent = false;
}

void arriveSupervisor(CorruptQueue *cq) {
    printf("Supervisor present\n");
    cq->supervisorPresent = true;
    // Transfer VIP stack to queue
    while (!isStackEmpty(&cq->vs)) {
        char *name = pop(&cq->vs);
        enqueue(&cq->rq, name);
        free(name);
    }
}

void leaveSupervisor(CorruptQueue *cq) {
    printf("Supervisor not here\n");
    cq->supervisorPresent = false;
}

void lineup(CorruptQueue *cq, const char *name, const char *type) {
    if (cq->supervisorPresent) {
        enqueue(&cq->rq, name);
        printf("%s client %s lines up at RegularQueue\n", type, name);
    } else {
        if (strcmp(type, "VIP") == 0) {
            push(&cq->vs, name);
            printf("VIP client %s lines up at VIPStack\n", name);
        } else {
            enqueue(&cq->rq, name);
            printf("Regular client %s lines up at RegularQueue\n", name);
        }
    }
    printf("Supervisor is %s\n", cq->supervisorPresent ? "present" : "not present");
}

void serve(CorruptQueue *cq) {
    char *name = NULL;
    if (!isStackEmpty(&cq->vs)) {
        name = pop(&cq->vs);
        printf("Now serving %s from VIPStack\n", name);
    } else if (!isQueueEmpty(&cq->rq)) {
        name = dequeue(&cq->rq);
        printf("Now serving %s from RegularQueue\n", name);
    } else {
        printf("No clients to serve\n");
    }
    if (name) free(name);
}

// CQSimulation: Main function
int main() {
    FILE *file = fopen("officeinput.txt", "r");
    if (!file) {
        printf("Error: Cannot open officeinput.txt\n");
        return 1;
    }

    CorruptQueue cq;
    initCorruptQueue(&cq);

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char command[20], name[100], type[20];
        if (sscanf(line, "lineup,%[^,],%s", name, type) == 2) {
            lineup(&cq, name, type);
        } else if (strncmp(line, "serve", 5) == 0) {
            serve(&cq);
        } else if (strncmp(line, "arrive, supervisor", 18) == 0) {
            arriveSupervisor(&cq);
        } else if (strncmp(line, "leave, supervisor", 17) == 0) {
            leaveSupervisor(&cq);
        }
    }

    fclose(file);
    return 0;
}
