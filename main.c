#include <stdio.h>
#include <stdlib.h>
#include "scheduler.h"

#define MAX 10

int safeInput() {
    int x;
    while (scanf("%d", &x) != 1) {
        printf("Invalid input! Enter a number: ");
        while (getchar() != '\n');
    }
    return x;
}

int main() {
    Task tasks[MAX];
    int n = 0;
    int choice;

    while (1) {
        printf("\n===== AI TASK SCHEDULER =====\n");
        printf("1. Add Task\n");
        printf("2. View Tasks\n");
        printf("3. Run Scheduler\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        choice = safeInput();

        switch (choice) {
            case 1:
                addTask(tasks, &n);
                break;
            case 2:
                displayTasks(tasks, n);
                break;
            case 3:
                runScheduler(tasks, n);
                break;
            case 4:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}