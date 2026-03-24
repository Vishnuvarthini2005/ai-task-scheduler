#ifndef TASK_H
#define TASK_H

typedef struct {
    int id;
    int priority;
    int burst_time;
    int waiting_time;
} Task;

#endif