#include <iostream>
#include "task_list.h"
#include "task_graph.h"

int main() {
    TaskLinkedList taskList;

    Task t1{1, "Setup Repository", "Malak", 3, "2026-12-10", 100, false, 0};
    Task t2{2, "Design Data Models", "Malak", 1, "2026-12-12", 60, false, 1};
    Task t3{3, "Implement Graph Module", "Malak", 2, "2026-12-15", 20, true, 2};
    Task t4{4, "Final Testing", "Malak", 3, "2026-12-18", 0, false, 3};

    addTask(taskList, t1);
    addTask(taskList, t2);
    addTask(taskList, t3);
    addTask(taskList, t4);

    std::cout << "\n--- All Tasks ---\n";
    displayTasks(taskList);

    TaskNode* found = linearSearchById(taskList, 2);
    if (found != nullptr) {
        std::cout << "\nFound task ID 2: " << found->data.title << "\n";
    }

    updateTask(taskList, 3, 1, 75, false);
    deleteTask(taskList, 4);

    std::cout << "\n--- Tasks After Update & Delete ---\n";
    displayTasks(taskList);

    TaskGraph depGraph;
    initGraph(depGraph, 4);
    buildGraphFromTasks(depGraph, taskList);

    std::cout << "\n--- Task Dependencies ---\n";
    displayDependencies(depGraph);

    if (hasCycle(depGraph)) {
        std::cout << "\nCycle detected in task dependencies!\n";
    } else {
        std::cout << "\nNo cycle detected. Dependencies are valid.\n";
    }

    clearGraph(depGraph);
    clearTasks(taskList);

    return 0;
}

   

 
