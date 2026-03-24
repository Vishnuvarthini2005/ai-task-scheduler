#include <stdio.h>
#include <unistd.h>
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

void addTask(Task tasks[], int *n) {
    if (*n >= MAX) {
        printf("Task limit reached!\n");
        return;
    }

    printf("\nEnter Task ID: ");
    tasks[*n].id = safeInput();

    printf("Enter Priority (higher = important): ");
    tasks[*n].priority = safeInput();

    printf("Enter Burst Time: ");
    tasks[*n].burst_time = safeInput();

    tasks[*n].waiting_time = 0;

    printf("Task added successfully!\n");
    (*n)++;
}

void displayTasks(Task tasks[], int n) {
    if (n == 0) {
        printf("No tasks available!\n");
        return;
    }

    printf("\nID\tPriority\tBurst\tWaiting\n");

    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t\t%d\t%d\n",
               tasks[i].id,
               tasks[i].priority,
               tasks[i].burst_time,
               tasks[i].waiting_time);
    }
}

void sortByPriority(Task tasks[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (tasks[i].priority < tasks[j].priority) {
                Task temp = tasks[i];
                tasks[i] = tasks[j];
                tasks[j] = temp;
            }
        }
    }
}

void runScheduler(Task tasks[], int n) {
    if (n == 0) {
        printf("No tasks to schedule!\n");
        return;
    }

    int time_slice = 2;
    int remaining[MAX];

    for (int i = 0; i < n; i++) {
        remaining[i] = tasks[i].burst_time;
    }

    printf("\n--- AI Scheduler Started ---\n");

    int completed;
    do {
        completed = 1;

        sortByPriority(tasks, n);

        for (int i = 0; i < n; i++) {
            if (remaining[i] > 0) {
                completed = 0;

                printf("Running Task %d | Priority: %d | Remaining: %d\n",
                       tasks[i].id,
                       tasks[i].priority,
                       remaining[i]);

                sleep(1);

                if (remaining[i] > time_slice) {
                    remaining[i] -= time_slice;
                    tasks[i].waiting_time += time_slice;
                } else {
                    remaining[i] = 0;
                    printf("Task %d completed!\n", tasks[i].id);
                }

                // AI Logic
                if (tasks[i].waiting_time > 4) {
                    tasks[i].priority++;
                    printf("AI Boost: Task %d priority increased to %d\n",
                           tasks[i].id,
                           tasks[i].priority);
                }

                if (tasks[i].burst_time > 6) {
                    tasks[i].priority--;
                    printf("AI Adjust: Task %d priority decreased to %d\n",
                           tasks[i].id,
                           tasks[i].priority);
                }
            }
        }

    } while (!completed);

    printf("\nAll tasks completed with AI scheduling!\n");
}