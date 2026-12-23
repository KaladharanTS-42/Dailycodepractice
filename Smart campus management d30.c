#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 100
#define HASH 101
#define MAX 50

typedef struct Student {
    int id, marks;
    char name[50];
    struct Student *next;
} Student;

typedef struct Room {
    int room;
    struct Room *left, *right;
} Room;

typedef struct History {
    char action[100];
    struct History *prev, *next;
} History;

Student *head = NULL;
Student *hashTable[HASH];
Room *root = NULL;
History *hHead = NULL, *hTail = NULL;

int undoStack[SIZE], top = -1;

/* Normal Queue */
int queue[SIZE], front = 0, rear = -1;

/* Circular Queue */
int shuttle[SIZE], cFront = -1, cRear = -1;

/* Priority Queue */
int urgent[SIZE], priority[SIZE], pSize = 0;

/* Hashing */
int hashFunction(int id) {
    return id % HASH;
}

void insertHash(Student *s) {
    int i = hashFunction(s->id);

    while (hashTable[i] != NULL)
        i = (i + 1) % HASH;

    hashTable[i] = s;
}

Student *searchHash(int id) {
    int i = hashFunction(id);
    int start = i;

    while (hashTable[i] != NULL) {
        if (hashTable[i]->id == id)
            return hashTable[i];

        i = (i + 1) % HASH;

        if (i == start)
            break;
    }

    return NULL;
}

void rebuildHash() {
    int i;
    for (i = 0; i < HASH; i++)
        hashTable[i] = NULL;

    Student *temp = head;

    while (temp != NULL) {
        insertHash(temp);
        temp = temp->next;
    }
}

/* Doubly Linked List - Activity History */
void addHistory(char action[]) {
    History *newNode = malloc(sizeof(History));

    strcpy(newNode->action, action);
    newNode->next = NULL;
    newNode->prev = hTail;

    if (hHead == NULL)
        hHead = newNode;
    else
        hTail->next = newNode;

    hTail = newNode;
}

void displayHistory() {
    History *temp = hHead;

    printf("\n--- Campus Activity History ---\n");

    while (temp != NULL) {
        printf("%s\n", temp->action);
        temp = temp->next;
    }
}

/* Student Registration - Linked List + Stack + Hashing */
void registerStudent() {
    Student *newNode = malloc(sizeof(Student));

    printf("Enter Student ID: ");
    scanf("%d", &newNode->id);

    if (searchHash(newNode->id) != NULL) {
        printf("Student ID already exists!\n");
        free(newNode);
        return;
    }

    printf("Enter Student Name: ");
    scanf(" %49[^\n]", newNode->name);

    printf("Enter Marks: ");
    scanf("%d", &newNode->marks);

    if (newNode->marks < 0 || newNode->marks > 100) {
        printf("Invalid marks!\n");
        free(newNode);
        return;
    }

    newNode->next = head;
    head = newNode;

    insertHash(newNode);

    undoStack[++top] = newNode->id;

    addHistory("New student registered");

    printf("Student registered successfully!\n");
}

/* Student Search - Hashing */
void searchStudent() {
    int id;

    printf("Enter Student ID: ");
    scanf("%d", &id);

    Student *s = searchHash(id);

    if (s == NULL) {
        printf("Student not found!\n");
    } else {
        printf("\nStudent Details\n");
        printf("ID    : %d\n", s->id);
        printf("Name  : %s\n", s->name);
        printf("Marks : %d\n", s->marks);
    }
}

/* Undo Registration - Stack */
void undoRegistration() {
    if (top == -1) {
        printf("Nothing to undo!\n");
        return;
    }

    int id = undoStack[top--];

    Student *temp = head, *prev = NULL;

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp != NULL) {
        if (prev == NULL)
            head = temp->next;
        else
            prev->next = temp->next;

        free(temp);
        rebuildHash();

        addHistory("Student registration undone");
        printf("Registration undone successfully!\n");
    }
}

/* Normal Service Requests - Queue */
void addRequest() {
    int id;

    if (rear == SIZE - 1) {
        printf("Request queue is full!\n");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &id);

    if (searchHash(id) == NULL) {
        printf("Student not found!\n");
        return;
    }

    queue[++rear] = id;

    addHistory("Normal service request added");
    printf("Request added successfully!\n");
}

void processRequest() {
    if (front > rear) {
        printf("No normal requests available!\n");
        return;
    }

    printf("Processing request for Student ID: %d\n",
           queue[front++]);

    addHistory("Normal service request processed");
}

/* Priority Queue - Urgent Requests */
void addUrgentRequest() {
    int id, p;

    if (pSize == SIZE) {
        printf("Priority queue is full!\n");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &id);

    if (searchHash(id) == NULL) {
        printf("Student not found!\n");
        return;
    }

    printf("Enter Priority (1 = Highest): ");
    scanf("%d", &p);

    if (p < 1) {
        printf("Invalid priority!\n");
        return;
    }

    int i = pSize++;

    while (i > 0 && priority[(i - 1) / 2] > p) {
        urgent[i] = urgent[(i - 1) / 2];
        priority[i] = priority[(i - 1) / 2];
        i = (i - 1) / 2;
    }

    urgent[i] = id;
    priority[i] = p;

    addHistory("Urgent request added");
    printf("Urgent request added!\n");
}

void processUrgent() {
    if (pSize == 0) {
        printf("No urgent requests!\n");
        return;
    }

    printf("Processing urgent request for Student ID: %d\n",
           urgent[0]);

    int lastID = urgent[--pSize];
    int lastPriority = priority[pSize];

    if (pSize > 0) {
        int i = 0, child;

        while (2 * i + 1 < pSize) {
            child = 2 * i + 1;

            if (child + 1 < pSize &&
                priority[child + 1] < priority[child])
                child++;

            if (lastPriority <= priority[child])
                break;

            urgent[i] = urgent[child];
            priority[i] = priority[child];
            i = child;
        }

        urgent[i] = lastID;
        priority[i] = lastPriority;
    }

    addHistory("Urgent request processed");
}

/* Circular Queue - Shuttle Management */
void addShuttleRequest() {
    int id;

    if ((cRear + 1) % SIZE == cFront) {
        printf("Shuttle queue is full!\n");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &id);

    if (searchHash(id) == NULL) {
        printf("Student not found!\n");
        return;
    }

    if (cFront == -1)
        cFront = 0;

    cRear = (cRear + 1) % SIZE;
    shuttle[cRear] = id;

    printf("Shuttle request added!\n");
    addHistory("Shuttle request added");
}

void processShuttle() {
    if (cFront == -1) {
        printf("No shuttle requests!\n");
        return;
    }

    printf("Shuttle request completed for Student ID: %d\n",
           shuttle[cFront]);

    if (cFront == cRear)
        cFront = cRear = -1;
    else
        cFront = (cFront + 1) % SIZE;

    addHistory("Shuttle request processed");
}

/* BST - Campus Room Management */
Room *insertRoom(Room *r, int number) {
    if (r == NULL) {
        Room *newNode = malloc(sizeof(Room));
        newNode->room = number;
        newNode->left = newNode->right = NULL;
        return newNode;
    }

    if (number < r->room)
        r->left = insertRoom(r->left, number);
    else if (number > r->room)
        r->right = insertRoom(r->right, number);

    return r;
}

int searchRoom(Room *r, int number) {
    if (r == NULL)
        return 0;

    if (r->room == number)
        return 1;

    if (number < r->room)
        return searchRoom(r->left, number);

    return searchRoom(r->right, number);
}

void roomManagement() {
    int number;

    printf("Enter Room Number: ");
    scanf("%d", &number);

    root = insertRoom(root, number);

    printf("Room added to campus records!\n");
    addHistory("Campus room record added");

    printf("Search another room number: ");
    scanf("%d", &number);

    if (searchRoom(root, number))
        printf("Room found!\n");
    else
        printf("Room not found!\n");
}

/* Max Heap + Array + Bubble Sort - Student Ranking */
void displayRanking() {
    int marks[MAX], count = 0;
    Student *temp = head;

    while (temp != NULL && count < MAX) {
        marks[count++] = temp->marks;
        temp = temp->next;
    }

    if (count == 0) {
        printf("No student records!\n");
        return;
    }

    /* Bubble Sort */
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (marks[j] < marks[j + 1]) {
                int t = marks[j];
                marks[j] = marks[j + 1];
                marks[j + 1] = t;
            }
        }
    }

    printf("\n--- Student Marks Ranking ---\n");

    for (int i = 0; i < count; i++)
        printf("%d. Marks: %d\n", i + 1, marks[i]);

    addHistory("Student ranking viewed");
}

/* Graph - Campus Navigation */
int graph[5][5] = {
    {0, 1, 1, 0, 0},
    {1, 0, 0, 1, 0},
    {1, 0, 0, 1, 1},
    {0, 1, 1, 0, 1},
    {0, 0, 1, 1, 0}
};

char *places[5] = {
    "Main Gate", "Library", "Canteen",
    "Computer Lab", "Auditorium"
};

void BFS(int start) {
    int visited[5] = {0};
    int q[5], f = 0, r = 0;

    q[r++] = start;
    visited[start] = 1;

    printf("BFS Route: ");

    while (f < r) {
        int v = q[f++];
        printf("%s -> ", places[v]);

        for (int i = 0; i < 5; i++) {
            if (graph[v][i] && !visited[i]) {
                visited[i] = 1;
                q[r++] = i;
            }
        }
    }

    printf("End\n");
}

void DFS(int v, int visited[]) {
    visited[v] = 1;
    printf("%s -> ", places[v]);

    for (int i = 0; i < 5; i++) {
        if (graph[v][i] && !visited[i])
            DFS(i, visited);
    }
}

void campusNavigation() {
    int choice, start;
    int visited[5] = {0};

    printf("\nCampus Locations:\n");

    for (int i = 0; i < 5; i++)
        printf("%d. %s\n", i, places[i]);

    printf("Enter starting location (0-4): ");
    scanf("%d", &start);

    if (start < 0 || start > 4) {
        printf("Invalid location!\n");
        return;
    }

    printf("1. BFS Route\n2. DFS Route\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1)
        BFS(start);
    else if (choice == 2) {
        printf("DFS Route: ");
        DFS(start, visited);
        printf("End\n");
    } else {
        printf("Invalid choice!\n");
        return;
    }

    addHistory("Campus navigation used");
}

int main() {
    int choice;

    do {
        printf("\n===== SMART CAMPUS MANAGEMENT SYSTEM =====\n");
        printf("1. Student Registration\n");
        printf("2. Search Student\n");
        printf("3. Undo Registration\n");
        printf("4. Add Normal Service Request\n");
        printf("5. Process Normal Request\n");
        printf("6. Add Urgent Request\n");
        printf("7. Process Urgent Request\n");
        printf("8. Add Shuttle Request\n");
        printf("9. Process Shuttle Request\n");
        printf("10. Campus Room Management\n");
        printf("11. Student Ranking\n");
        printf("12. Campus Navigation\n");
        printf("13. Activity History\n");
        printf("14. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: registerStudent(); break;
            case 2: searchStudent(); break;
            case 3: undoRegistration(); break;
            case 4: addRequest(); break;
            case 5: processRequest(); break;
            case 6: addUrgentRequest(); break;
            case 7: processUrgent(); break;
            case 8: addShuttleRequest(); break;
            case 9: processShuttle(); break;
            case 10: roomManagement(); break;
            case 11: displayRanking(); break;
            case 12: campusNavigation(); break;
            case 13: displayHistory(); break;
            case 14: printf("Thank you!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 14);

    return 0;
}
