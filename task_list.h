#ifndef TASK_LIST_H
#define TASK_LIST_H

#include "task.h"

struct TaskNode {
    Task data;
    TaskNode* next;
};

struct TaskLinkedList {
    TaskNode* head = nullptr;
};

bool addTask(TaskLinkedList& list, const Task& task);
TaskNode* searchTask(const TaskLinkedList& list, int id);
TaskNode* linearSearchById(const TaskLinkedList& list, int id);
bool updateTask(TaskLinkedList& list, int id, int newPriority, int newProgress, bool newDelayed);
bool deleteTask(TaskLinkedList& list, int id);
void displayTasks(const TaskLinkedList& list);
void clearTasks(TaskLinkedList& list);

#endif