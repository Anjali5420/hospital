#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 100
typedef struct {
    char name[50];
    int age;
    int priority; 
} Patient;
typedef struct {
    Patient patients[MAX];
    int size;
} PriorityQueue;
void initQueue(PriorityQueue *pq) {
    pq->size = 0;
}
void insertPatient(PriorityQueue *pq, char name[], int age, int priority) {
    if (pq->size == MAX) {
        printf("Queue is full. Cannot add more patients.\n");
        return;
    }
    Patient newPatient;
    strcpy(newPatient.name, name);
    newPatient.age = age;
    newPatient.priority = priority;

    int i = pq->size - 1;
    while (i >= 0 && pq->patients[i].priority > newPatient.priority) {
        pq->patients[i + 1] = pq->patients[i];
        i--;
    }
    pq->patients[i + 1] = newPatient;
    pq->size++;

    printf("? Patient '%s' added successfully!\n", name);
}
void treatPatient(PriorityQueue *pq) {
    if (pq->size == 0) {
        printf("No patients to treat.\n");
        return;
    }
    Patient p = pq->patients[0];

    for (int i = 0; i < pq->size - 1; i++)
        pq->patients[i] = pq->patients[i + 1];
    pq->size--;
    printf("\n?? Treating patient: %s | Age: %d | Priority: %d\n", p.name, p.age, p.priority);
}
void displayPatients(PriorityQueue *pq) {
    if (pq->size == 0) {
        printf("No patients in the waiting list.\n");
        return;
    }
    printf("\n--- ?? Current Waiting List ---\n");
    printf("%-20s %-10s %-10s\n", "Name", "Age", "Priority");
    printf("--------------------------------------\n");
    for (int i = 0; i < pq->size; i++) {
        printf("%-20s %-10d %-10d\n", pq->patients[i].name, pq->patients[i].age, pq->patients[i].priority);
    }
    printf("--------------------------------------\n");
}
int main() {
    PriorityQueue pq;
    initQueue(&pq);
    int choice;
    char name[50];
    int age, priority;
    printf("\n=== Hospital Patient Management System ===\n");
    while (1) {
        printf("\n1. Add Patient\n");
        printf("2. Treat Patient\n");
        printf("3. Display Waiting List\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("\nEnter patient name: ");
                scanf("%s", name);
                printf("Enter age: ");
                scanf("%d", &age);
                printf("Enter priority (1=High, 2=Medium, 3=Low): ");
                scanf("%d", &priority);
                insertPatient(&pq, name, age, priority);
                break;
            case 2:
                treatPatient(&pq);
                break;
            case 3:
                displayPatients(&pq);
                break;
            case 4:
                printf("Exiting... Stay healthy!\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

