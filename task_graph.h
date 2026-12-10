#ifndef TASK_GRAPH_H
#define TASK_GRAPH_H

#include "task_list.h"

struct AdjNode {
    int taskId;
    AdjNode* next;
};

struct GraphVertex {
    int taskId;
    AdjNode* adjHead;
};

struct TaskGraph {
    GraphVertex* vertices;
    int vertexCount;
    int capacity;
};

void initGraph(TaskGraph& graph, int initialCapacity = 10);
void buildGraphFromTasks(TaskGraph& graph, const TaskLinkedList& list);
void displayDependencies(const TaskGraph& graph);
bool hasCycle(const TaskGraph& graph);
void clearGraph(TaskGraph& graph);

#endif