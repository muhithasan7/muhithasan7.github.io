

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME    50
#define MAX_DEPT    30
#define HASH_SIZE   101
#define MAX_HEAP    200
#define MAX_STACK   200

/*Severity levels*/
typedef enum { ROUTINE = 0, URGENT = 1, CRITICAL = 2 } Severity;

const char *severityName(Severity s) {
    switch (s) {
        case CRITICAL:
         return "CRITICAL";
        case URGENT:  
         return "URGENT";
        default:    
           return "ROUTINE";
    }
}

/* Ticket */
typedef struct Ticket {
    int id;
    char patientName[MAX_NAME];
    char department[MAX_DEPT];
    Severity severity;
    int arrivalOrder;      
    int served;            
} Ticket;

int ticketCounter = 1000;
int arrivalClock  = 0;


typedef struct QNode {
    Ticket *ticket;
    struct QNode *next;
} QNode;

typedef struct {
    QNode *front, *rear;
    int size;
} Queue;

void queueInit(Queue *q) { q->front = q->rear = NULL; q->size = 0; }

void enqueue(Queue *q, Ticket *t) {
    QNode *node = malloc(sizeof(QNode));
    node->ticket = t;
    node->next = NULL;
    if (q->rear == NULL) { q->front = q->rear = node; }
    else { q->rear->next = node; q->rear = node; }
    q->size++;
}

Ticket *dequeue(Queue *q) {
    if (q->front == NULL) return NULL;
    QNode *temp = q->front;
    Ticket *t = temp->ticket;
    q->front = q->front->next;
    if (q->front == NULL) q->rear = NULL;
    free(temp);
    q->size--;
    return t;
}

Ticket *queuePeek(Queue *q) { return q->front ? q->front->ticket : NULL; }
int queueIsEmpty(Queue *q) { return q->size == 0; }


typedef struct {
    Ticket *heap[MAX_HEAP];
    int size;
} PriorityQueue;

void pqInit(PriorityQueue *pq) { pq->size = 0; }


int higherPriority(Ticket *a, Ticket *b) {
    if (a->severity != b->severity) return a->severity > b->severity;
    return a->arrivalOrder < b->arrivalOrder; /* earlier arrival wins tie */
}

void pqSwap(Ticket **a, Ticket **b) { Ticket *tmp = *a; *a = *b; *b = tmp; }

void pqInsert(PriorityQueue *pq, Ticket *t) {
    if (pq->size >= MAX_HEAP) { printf("Priority queue full!\n"); return; }
    int i = pq->size++;
    pq->heap[i] = t;
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (higherPriority(pq->heap[i], pq->heap[parent])) {
            pqSwap(&pq->heap[i], &pq->heap[parent]);
            i = parent;
        } else break;
    }
}

Ticket *pqExtractMax(PriorityQueue *pq) {
    if (pq->size == 0) return NULL;
    Ticket *top = pq->heap[0];
    pq->heap[0] = pq->heap[--pq->size];
    int i = 0;
    while (1) {
        int left = 2*i+1, right = 2*i+2, best = i;
        if (left < pq->size && higherPriority(pq->heap[left], pq->heap[best])) best = left;
        if (right < pq->size && higherPriority(pq->heap[right], pq->heap[best])) best = right;
        if (best == i) break;
        pqSwap(&pq->heap[i], &pq->heap[best]);
        i = best;
    }
    return top;
}

int pqIsEmpty(PriorityQueue *pq) { return pq->size == 0; }


typedef struct HNode {
    Ticket *ticket;
    struct HNode *next;
} HNode;

HNode *hashTable[HASH_SIZE];

int hashFunc(int id) { return id % HASH_SIZE; }

void hashInsert(Ticket *t) {
    int idx = hashFunc(t->id);
    HNode *node = malloc(sizeof(HNode));
    node->ticket = t;
    node->next = hashTable[idx];
    hashTable[idx] = node;
}

Ticket *hashLookup(int id) {
    int idx = hashFunc(id);
    HNode *cur = hashTable[idx];
    while (cur) {
        if (cur->ticket->id == id) return cur->ticket;
        cur = cur->next;
    }
    return NULL;
}

void hashDelete(int id) {
    int idx = hashFunc(id);
    HNode *cur = hashTable[idx], *prev = NULL;
    while (cur) {
        if (cur->ticket->id == id) {
            if (prev) prev->next = cur->next; else hashTable[idx] = cur->next;
            free(cur);
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}


typedef struct HistNode {
    Ticket *ticket;
    struct HistNode *prev, *next;
} HistNode;

typedef struct {
    HistNode *head, *tail;
} History;

History visitHistory;

void historyInit(History *h) { h->head = h->tail = NULL; }

void historyAdd(History *h, Ticket *t) {
    HistNode *node = malloc(sizeof(HistNode));
    node->ticket = t;
    node->prev = h->tail;
    node->next = NULL;
    if (h->tail) h->tail->next = node; else h->head = node;
    h->tail = node;
}

void historyPrintAll(History *h) {
    if (!h->head) { printf("  (no visit history yet)\n"); return; }
    HistNode *cur = h->head;
    while (cur) {
        Ticket *t = cur->ticket;
        printf("  [#%d] %-15s Dept:%-12s Severity:%-9s Status:%s\n",
               t->id, t->patientName, t->department, severityName(t->severity),
               t->served ? "SERVED" : "WAITING");
        cur = cur->next;
    }
}


typedef struct {
    Ticket *items[MAX_STACK];
    int top;
} Stack;

Stack undoStack;

void stackInit(Stack *s) { s->top = -1; }
void stackPush(Stack *s, Ticket *t) {
    if (s->top >= MAX_STACK - 1) return;
    s->items[++s->top] = t;
}
Ticket *stackPop(Stack *s) {
    if (s->top < 0) return NULL;
    return s->items[s->top--];
}
int stackIsEmpty(Stack *s) { return s->top < 0; }


typedef struct BSTNode {
    Ticket *ticket;
    struct BSTNode *left, *right;
} BSTNode;

BSTNode *bstRoot = NULL;

BSTNode *bstInsert(BSTNode *root, Ticket *t) {
    if (root == NULL) {
        BSTNode *node = malloc(sizeof(BSTNode));
        node->ticket = t;
        node->left = node->right = NULL;
        return node;
    }
    if (strcmp(t->patientName, root->ticket->patientName) < 0)
        root->left = bstInsert(root->left, t);
    else
        root->right = bstInsert(root->right, t);
    return root;
}

void bstInorder(BSTNode *root) {
    if (root == NULL) return;
    bstInorder(root->left);
    Ticket *t = root->ticket;
    printf("  [#%d] %-15s Dept:%-12s Severity:%-9s Status:%s\n",
           t->id, t->patientName, t->department, severityName(t->severity),
           t->served ? "SERVED" : "WAITING");
    bstInorder(root->right);
}


Queue routineQueue;
PriorityQueue emergencyQueue;


Ticket *issueTicket(const char *name, const char *dept, Severity sev) {
    Ticket *t = malloc(sizeof(Ticket));
    t->id = ++ticketCounter;
    strncpy(t->patientName, name, MAX_NAME - 1);
    t->patientName[MAX_NAME - 1] = '\0';
    strncpy(t->department, dept, MAX_DEPT - 1);
    t->department[MAX_DEPT - 1] = '\0';
    t->severity = sev;
    t->arrivalOrder = ++arrivalClock;
    t->served = 0;

    
    hashInsert(t);

    
    if (sev == CRITICAL || sev == URGENT)
        pqInsert(&emergencyQueue, t);
    else
        enqueue(&routineQueue, t);

    
    historyAdd(&visitHistory, t);

    
    bstRoot = bstInsert(bstRoot, t);

    return t;
}


Ticket *serveNextTicket(void) {
    Ticket *t = NULL;
    if (!pqIsEmpty(&emergencyQueue)) {
        t = pqExtractMax(&emergencyQueue);
    } else if (!queueIsEmpty(&routineQueue)) {
        t = dequeue(&routineQueue);
    }
    if (t) {
        t->served = 1;
        stackPush(&undoStack, t);   
        hashDelete(t->id);          
    }
    return t;
}


void undoLastServe(void) {
    Ticket *t = stackPop(&undoStack);
    if (!t) { printf("\nNothing to undo.\n"); return; }
    t->served = 0;
    hashInsert(t);
    if (t->severity == CRITICAL || t->severity == URGENT)
        pqInsert(&emergencyQueue, t);
    else {
        
        QNode *node = malloc(sizeof(QNode));
        node->ticket = t;
        node->next = routineQueue.front;
        routineQueue.front = node;
        if (routineQueue.rear == NULL) routineQueue.rear = node;
        routineQueue.size++;
    }
    printf("\nUndo successful: Ticket #%d (%s) returned to waiting.\n", t->id, t->patientName);
}


void printHeader(void) {
    printf("\n=======================================================\n");
    printf("        PATIENT TICKET MANAGEMENT SYSTEM - MAIN MENU\n");
    printf("=======================================================\n");
}

void printMenu(void) {
    printHeader();
    printf(" 1. Issue new ticket (Patient / Front-desk)\n");
    printf(" 2. Serve next ticket (Staff / Counter)\n");
    printf(" 3. Lookup ticket by ID (Hash Table)\n");
    printf(" 4. View routine queue (FIFO)\n");
    printf(" 5. View emergency queue (Priority order)\n");
    printf(" 6. View full visit history (Linked List)\n");
    printf(" 7. View sorted tickets by name (BST)\n");
    printf(" 8. Undo last serve action (Stack)\n");
    printf(" 0. Exit\n");
    printf("--------------\n");
    printf("Enter choice: ");
}

void flushInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void uiIssueTicket(void) {
    char name[MAX_NAME], dept[MAX_DEPT];
    int sevChoice;

    printf("\n--- Issue New Ticket ---\n");
    printf("Patient name: ");
    fgets(name, MAX_NAME, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Department (e.g., Outpatient, ER, Cardiology): ");
    fgets(dept, MAX_DEPT, stdin);
    dept[strcspn(dept, "\n")] = '\0';

    printf("Severity  [0] Routine  [1] Urgent  [2] Critical: ");
    scanf("%d", &sevChoice);
    flushInput();
    if (sevChoice < 0 || sevChoice > 2) sevChoice = 0;

    Ticket *t = issueTicket(name, dept, (Severity)sevChoice);
    printf("\nTicket issued -> ID #%d | %s | Dept: %s | Severity: %s\n",
           t->id, t->patientName, t->department, severityName(t->severity));
}

void uiServeNext(void) {
    printf("\n--- Serve Next Ticket ---\n");
    Ticket *t = serveNextTicket();
    if (!t) {
        printf("No patients waiting.\n");
        return;
    }
    printf("Now serving -> Ticket #%d | %s | Dept: %s | Severity: %s\n",
           t->id, t->patientName, t->department, severityName(t->severity));
}

void uiLookup(void) {
    int id;
    printf("\n--- Ticket Lookup ---\n");
    printf("Enter ticket ID: ");
    scanf("%d", &id);
    flushInput();
    Ticket *t = hashLookup(id);
    if (!t) {
        printf("No active ticket found with ID #%d (may already be served).\n", id);
        return;
    }
    printf("Found -> #%d | %s | Dept: %s | Severity: %s | Status: %s\n",
           t->id, t->patientName, t->department, severityName(t->severity),
           t->served ? "SERVED" : "WAITING");
}

void uiViewRoutine(void) {
    printf("\n--- Routine Queue (FRONT -> REAR) ---\n");
    if (queueIsEmpty(&routineQueue)) { printf("  (empty)\n"); return; }
    QNode *cur = routineQueue.front;
    int pos = 1;
    while (cur) {
        Ticket *t = cur->ticket;
        printf("  %d. #%d  %-15s Dept:%-12s Wait Position: %d\n",
               pos, t->id, t->patientName, t->department, pos);
        cur = cur->next;
        pos++;
    }
}

void uiViewEmergency(void) {
    printf("\n--- Emergency Priority Queue (heap order) ---\n");
    if (pqIsEmpty(&emergencyQueue)) { printf("  (empty)\n"); return; }
    for (int i = 0; i < emergencyQueue.size; i++) {
        Ticket *t = emergencyQueue.heap[i];
        printf("  #%d  %-15s Dept:%-12s Severity:%-9s\n",
               t->id, t->patientName, t->department, severityName(t->severity));
    }
}

void uiViewHistory(void) {
    printf("\n--- Full Visit History (chronological) ---\n");
    historyPrintAll(&visitHistory);
}

void uiViewSorted(void) {
    printf("\n--- Tickets Sorted by Patient Name (BST in-order) ---\n");
    if (!bstRoot) { printf("  (no tickets yet)\n"); return; }
    bstInorder(bstRoot);
}

void uiUndo(void) {
    undoLastServe();
}

int main(void) {
    queueInit(&routineQueue);
    pqInit(&emergencyQueue);
    historyInit(&visitHistory);
    stackInit(&undoStack);
    for (int i = 0; i < HASH_SIZE; i++) hashTable[i] = NULL;

    int choice;
    printf("Welcome to the Patient Ticket Management System\n");
    printf("(Supports multiple users: patients issuing tickets and staff serving them)\n");

    do {
        printMenu();
        if (scanf("%d", &choice) != 1) { flushInput(); choice = -1; continue; }
        flushInput();

        switch (choice) {
            case 1: uiIssueTicket();   break;
            case 2: uiServeNext();    break;
            case 3: uiLookup();        break;
            case 4: uiViewRoutine();   break;
            case 5: uiViewEmergency(); break;
            case 6: uiViewHistory();   break;
            case 7: uiViewSorted();    break;
            case 8: uiUndo();          break;
            case 0: printf("\nExiting system. Goodbye!\n"); break;
            default: printf("\nInvalid choice, try again.\n");
        }
    } while (choice != 0);

    return 0;
}