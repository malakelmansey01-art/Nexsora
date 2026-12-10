# Nexsora

Task and dependency management system in C++ using a dynamic **Singly Linked List** (`TaskLinkedList`) for task storage and CRUD operations, and a **Directed Graph** (`TaskGraph`) for modeling task dependencies and detecting cyclic dependencies.

## Team Members
- **Malak Sameh  ** — ID: `25030299`
- **Eatemad Wael** — ID: `25030366`
- **Sara Mohamed** — ID: `25030486`
- **Mariem Ebrahim** — ID: `25030463`

## Course
- **Data Structures**

## Project Structure
- `task.h`: Task structure definition and fields.
- `task_list.h` / `task_list.cpp`: Linked list implementation (`addTask`, `displayTasks`, `linearSearchById`, `updateTask`, `deleteTask`, `clearTasks`).
- `task_graph.h` / `task_graph.cpp`: Directed graph implementation (`initGraph`, `buildGraphFromTasks`, `displayDependencies`, `hasCycle`, `clearGraph`).
- `main.cpp`: Test scenarios and execution flow.

## How to Run
Open the project folder in **VS Code** and run in the terminal:

```powershell
g++ main.cpp task_list.cpp task_graph.cpp -o nexsora; .\nexsora.exe