#include "task_graph.h"
#include <iostream>

void initGraph(TaskGraph& graph, int initialCapacity) {
    if (initialCapacity <= 0) {
        initialCapacity = 10;
    }
    graph.vertices = new GraphVertex[initialCapacity];
    graph.vertexCount = 0;
    graph.capacity = initialCapacity;

    for (int i = 0; i < graph.capacity; i++) {
        graph.vertices[i].taskId = -1;
        graph.vertices[i].adjHead = nullptr;
    }
}

static int findVertexIndex(const TaskGraph& graph, int taskId) {
    for (int i = 0; i < graph.vertexCount; i++) {
        if (graph.vertices[i].taskId == taskId) {
            return i;
        }
    }
    return -1;
}

static void addVertex(TaskGraph& graph, int taskId) {
    if (findVertexIndex(graph, taskId) != -1) {
        return;
    }

    if (graph.vertexCount == graph.capacity) {
        int newCapacity = graph.capacity * 2;
        GraphVertex* newVertices = new GraphVertex[newCapacity];

        for (int i = 0; i < graph.vertexCount; i++) {
            newVertices[i] = graph.vertices[i];
        }
        for (int i = graph.vertexCount; i < newCapacity; i++) {
            newVertices[i].taskId = -1;
            newVertices[i].adjHead = nullptr;
        }

        delete[] graph.vertices;
        graph.vertices = newVertices;
        graph.capacity = newCapacity;
    }

    graph.vertices[graph.vertexCount].taskId = taskId;
    graph.vertices[graph.vertexCount].adjHead = nullptr;
    graph.vertexCount++;
}

static void addDirectedEdge(TaskGraph& graph, int fromTaskId, int toTaskId) {
    addVertex(graph, fromTaskId);
    addVertex(graph, toTaskId);

    int fromIdx = findVertexIndex(graph, fromTaskId);
    if (fromIdx == -1) {
        return;
    }

    AdjNode* temp = graph.vertices[fromIdx].adjHead;
    while (temp != nullptr) {
        if (temp->taskId == toTaskId) {
            return;
        }
        temp = temp->next;
    }

    AdjNode* newNode = new AdjNode{toTaskId, graph.vertices[fromIdx].adjHead};
    graph.vertices[fromIdx].adjHead = newNode;
}

void buildGraphFromTasks(TaskGraph& graph, const TaskLinkedList& list) {
    clearGraph(graph);
    initGraph(graph, 10);

    TaskNode* current = list.head;
    while (current != nullptr) {
        addVertex(graph, current->data.id);
        if (current->data.dependsOnId > 0 && current->data.dependsOnId != current->data.id) {
            addDirectedEdge(graph, current->data.id, current->data.dependsOnId);
        }
        current = current->next;
    }
}

void displayDependencies(const TaskGraph& graph) {
    if (graph.vertexCount == 0) {
        std::cout << "Dependency graph is empty.\n";
        return;
    }

    std::cout << "--- Task Dependency Graph ---\n";
    for (int i = 0; i < graph.vertexCount; i++) {
        std::cout << "Task " << graph.vertices[i].taskId << " depends on: ";
        AdjNode* current = graph.vertices[i].adjHead;
        if (current == nullptr) {
            std::cout << "None";
        } else {
            while (current != nullptr) {
                std::cout << current->taskId;
                if (current->next != nullptr) {
                    std::cout << ", ";
                }
                current = current->next;
            }
        }
        std::cout << "\n";
    }
}

static bool dfsHasCycle(const TaskGraph& graph, int vIdx, int* state) {
    // state: 0 = unvisited, 1 = visiting (in current recursion stack), 2 = visited
    state[vIdx] = 1;

    AdjNode* adj = graph.vertices[vIdx].adjHead;
    while (adj != nullptr) {
        int nextIdx = findVertexIndex(graph, adj->taskId);
        if (nextIdx != -1) {
            if (state[nextIdx] == 1) {
                return true;
            }
            if (state[nextIdx] == 0 && dfsHasCycle(graph, nextIdx, state)) {
                return true;
            }
        }
        adj = adj->next;
    }

    state[vIdx] = 2;
    return false;
}

bool hasCycle(const TaskGraph& graph) {
    if (graph.vertexCount <= 1) {
        return false;
    }

    int* state = new int[graph.vertexCount];
    for (int i = 0; i < graph.vertexCount; i++) {
        state[i] = 0;
    }

    bool cycleFound = false;
    for (int i = 0; i < graph.vertexCount; i++) {
        if (state[i] == 0) {
            if (dfsHasCycle(graph, i, state)) {
                cycleFound = true;
                break;
            }
        }
    }

    delete[] state;
    return cycleFound;
}

void clearGraph(TaskGraph& graph) {
    if (graph.vertices != nullptr) {
        for (int i = 0; i < graph.capacity; i++) {
            AdjNode* current = graph.vertices[i].adjHead;
            while (current != nullptr) {
                AdjNode* nextNode = current->next;
                delete current;
                current = nextNode;
            }
            graph.vertices[i].adjHead = nullptr;
        }
        delete[] graph.vertices;
        graph.vertices = nullptr;
    }
    graph.vertexCount = 0;
    graph.capacity = 0;
}
