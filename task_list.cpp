#include "task_list.h"
#include <iostream>

bool addTask(TaskLinkedList& list, const Task& task) {
    if (task.id <= 0 || task.title.empty()) {
        std::cout << "Invalid task: ID must be positive and title cannot be empty.\n";
        return false;
    }

    if (!isValidPriority(task.priority)) {
        std::cout << "Invalid priority: must be 1, 2, or 3.\n";
        return false;
    }

    if (!isValidProgress(task.progress)) {
        std::cout << "Invalid progress: must be between 0 and 100.\n";
        return false;
    }

    if (task.dependsOnId == task.id) {
        std::cout << "Invalid dependency: a task cannot depend on itself.\n";
        return false;
    }

    TaskNode* current = list.head;
    while (current != nullptr) {
        if (current->data.id == task.id) {
            std::cout << "Task with ID " << task.id << " already exists.\n";
            return false;
        }
        current = current->next;
    }

    TaskNode* newNode = new TaskNode{task, nullptr};

    if (list.head == nullptr) {
        list.head = newNode;
    } else {
        current = list.head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode; 
    }

    return true;
}

TaskNode* linearSearchById(const TaskLinkedList& list, int id) {
    if (list.head == nullptr || id <= 0) {
        return nullptr;
    }

    TaskNode* current = list.head;
    while (current != nullptr) {
        if (current->data.id == id) {
            return current;
        }
        current = current->next;
    }

    return nullptr;
}

TaskNode* searchTask(const TaskLinkedList& list, int id) {
    return linearSearchById(list, id);
}

bool updateTask(TaskLinkedList& list, int id, int newPriority, int newProgress, bool newDelayed) {
    if (list.head == nullptr || id <= 0) {
        return false;
    }

    if (!isValidPriority(newPriority) || !isValidProgress(newProgress)) {
        std::cout << "Invalid update values: check priority (1-3) and progress (0-100).\n";
        return false;
    }

    TaskNode* current = list.head;
    while (current != nullptr) {
        if (current->data.id == id) {
            current->data.priority = newPriority;
            current->data.progress = newProgress;
            current->data.isDelayed = newDelayed;
            return true;
        }
        current = current->next;
    }

    return false;
}

bool deleteTask(TaskLinkedList& list, int id) {
    if (list.head == nullptr || id <= 0) {
        return false;
    }

    if (list.head->data.id == id) {
        TaskNode* temp = list.head;
        list.head = list.head->next;
        delete temp;
        return true;
    }

    TaskNode* prev = list.head;
    TaskNode* current = list.head->next;

    while (current != nullptr) {
        if (current->data.id == id) {
            prev->next = current->next;
            delete current;
            return true;
        }
        prev = current;
        current = current->next;
    }

    return false;
}

void displayTasks(const TaskLinkedList& list) {
    if (list.head == nullptr) {
        std::cout << "No tasks to display.\n";
        return;
    }

    TaskNode* current = list.head;
    while (current != nullptr) {
        printTask(current->data);
        current = current->next;
    }
}

void clearTasks(TaskLinkedList& list) {
    TaskNode* current = list.head;
    while (current != nullptr) {
        TaskNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    list.head = nullptr;
}