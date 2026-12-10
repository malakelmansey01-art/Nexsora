#ifndef TASK_H
#define TASK_H

#include <iostream>
#include <string>

struct Task {
    int id;
    std::string title;
    std::string assignee;
    int priority;
    std::string deadline;
    int progress;
    bool isDelayed;
    int dependsOnId;
};

inline bool isValidPriority(int priority) {
    return priority >= 1 && priority <= 3;
}

inline bool isValidProgress(int progress) {
    return progress >= 0 && progress <= 100;
}

inline void printTask(const Task& t) {
    std::cout << "ID: " << t.id
              << " | Title: " << t.title
              << " | Assignee: " << t.assignee
              << " | Priority: " << t.priority
              << " | Progress: " << t.progress << "%"
              << " | Delayed: " << (t.isDelayed ? "Yes" : "No")
              << " | DependsOn: " << (t.dependsOnId == 0 ? "None" : std::to_string(t.dependsOnId))
              << " | Deadline: " << t.deadline << std::endl;
}

#endif
