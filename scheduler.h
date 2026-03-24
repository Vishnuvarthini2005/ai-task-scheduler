#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "task.h"

void addTask(Task tasks[], int *n);
void displayTasks(Task tasks[], int n);
void runScheduler(Task tasks[], int n);

#endif