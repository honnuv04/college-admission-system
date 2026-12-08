#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 60

typedef struct Student {
    int app_no;
    char name[NAME_LEN];
    int marks;
    struct Student *next;
} Student;

typedef struct QueueNode {
    int app_no;
    struct QueueNode *next;
} QueueNode;

Student *students = NULL;
QueueNode *front = NULL, *rear = NULL;

Student *find_student(int app_no) {
    Student *p = students;
    while (p != NULL) {
        if (p->app_no == app_no) return p;
        p = p->next;
    }
    return NULL;
}

void add_student(void) {
    Student *node;
    int app_no, marks;
    char name[NAME_LEN];

    printf("Enter application number: ");
    if (scanf("%d", &app_no) != 1) return;
    if (find_student(app_no) != NULL) {
        printf("Application number already exists.\n");
        return;
    }

    printf("Enter student name (single word): ");
    if (scanf("%59s", name) != 1) return;
    printf("Enter marks (0-100): ");
    if (scanf("%d", &marks) != 1 || marks < 0 || marks > 100) {
        printf("Enter valid marks from 0 to 100.\n");
        return;
    }

    node = (Student *)malloc(sizeof(Student));
    if (node == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    node->app_no = app_no;
    strcpy(node->name, name);
    node->marks = marks;
    node->next = students;
    students = node;
    printf("Application registered successfully.\n");
}

void display_students(void) {
    Student *p = students;
    if (p == NULL) {
        printf("No student records available.\n");
        return;
    }
    printf("\n%-12s %-20s %-8s\n", "App. No.", "Name", "Marks");
    while (p != NULL) {
        printf("%-12d %-20s %-8d\n", p->app_no, p->name, p->marks);
        p = p->next;
    }
}

void enqueue_application(void) {
    int app_no;
    QueueNode *node;
    printf("Enter application number to queue: ");
    if (scanf("%d", &app_no) != 1) return;
    if (find_student(app_no) == NULL) {
        printf("Student record not found. Register first.\n");
        return;
    }

    node = (QueueNode *)malloc(sizeof(QueueNode));
    if (node == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    node->app_no = app_no;
    node->next = NULL;

    if (rear == NULL) front = rear = node;
    else {
        rear->next = node;
        rear = node;
    }
    printf("Application added to processing queue.\n");
}

void process_application(void) {
    QueueNode *temp;
    Student *s;
    if (front == NULL) {
        printf("No applications waiting.\n");
        return;
    }
    temp = front;
    front = front->next;
    if (front == NULL) rear = NULL;

    s = find_student(temp->app_no);
    if (s != NULL) {
        printf("Processing application %d: %s, Marks: %d\n",
               s->app_no, s->name, s->marks);
        if (s->marks >= 50) printf("Status: Eligible for admission review.\n");
        else printf("Status: Does not meet the sample eligibility cutoff.\n");
    }
    free(temp);
}

void search_student(void) {
    int app_no;
    Student *s;
    printf("Enter application number: ");
    if (scanf("%d", &app_no) != 1) return;
    s = find_student(app_no);
    if (s == NULL) printf("Student not found.\n");
    else printf("Found: %s | Application: %d | Marks: %d\n",
                s->name, s->app_no, s->marks);
}

void cleanup(void) {
    while (students != NULL) {
        Student *temp = students;
        students = students->next;
        free(temp);
    }
    while (front != NULL) {
        QueueNode *temp = front;
        front = front->next;
        free(temp);
    }
    rear = NULL;
}

int main(void) {
    int choice;
    do {
        printf("\n===== COLLEGE ADMISSION SYSTEM =====\n");
        printf("1. Register student\n");
        printf("2. Display students\n");
        printf("3. Add application to queue\n");
        printf("4. Process next application\n");
        printf("5. Search student\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }
        switch (choice) {
            case 1: add_student(); break;
            case 2: display_students(); break;
            case 3: enqueue_application(); break;
            case 4: process_application(); break;
            case 5: search_student(); break;
            case 6: printf("Exiting program.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 6);

    cleanup();
    return 0;
}
