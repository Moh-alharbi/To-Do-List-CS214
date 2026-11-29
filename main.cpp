#include <iostream>
#include <string>
#include <limits>
#include "Task.h"
#include "Stack.h"
#include "LinkedList.h"
#include "PriorityQueue.h"
#include "FileManager.h"

using namespace std;

const string DATA_FILE = "tasks.txt";

void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInputBuffer();
            return value;
        }
        cout << "Invalid input. Please enter a valid integer.\n";
        clearInputBuffer();
    }
}

int readPriority(const string& prompt) {
    while (true) {
        int p = readInt(prompt);
        if (p >= 0) {
            return p;
        }
        cout << "Priority must be 0 or greater.\n";
    }
}

bool readBoolStatus(const string& prompt) {
    while (true) {
        int status = readInt(prompt);
        if (status == 0) return false;
        if (status == 1) return true;
        cout << "Please enter 1 for Done or 0 for Not Done.\n";
    }
}

string readLine(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        if (!line.empty()) {
            return line;
        }
        cout << "Title cannot be empty. Please try again.\n";
    }
}

int generateNextId(LinkedList& list) {
    int maxId = 0;
    Node* curr = list.getHead();
    while (curr != nullptr) {
        if (curr->data.id > maxId) {
            maxId = curr->data.id;
        }
        curr = curr->next;
    }
    return maxId + 1;
}

bool isDuplicateId(LinkedList& list, int id) {
    return list.srchtsk(id) != nullptr;
}

void printSingleTask(const Task& t) {
    cout << "ID: " << t.id
         << " | Title: " << t.title
         << " | Priority: " << t.priority
         << " | Status: " << (t.isCompleted ? "Done" : "Not Done") << "\n";
}

void handleAddTask(LinkedList& list) {
    cout << "\n--- Add New Task ---\n";
    int choice = readInt("ID entry mode (1 = Auto-generate, 2 = Enter manually): ");
    int id;
    if (choice == 2) {
        id = readInt("Enter Task ID: ");
        if (id <= 0) {
            cout << "ID must be a positive integer.\n";
            return;
        }
        if (isDuplicateId(list, id)) {
            cout << "Error: A task with ID " << id << " already exists.\n";
            return;
        }
    } else {
        id = generateNextId(list);
        cout << "Assigned Task ID: " << id << "\n";
    }

    string title = readLine("Enter Task Title: ");
    int priority = readPriority("Enter Priority (higher number = higher priority): ");
    bool isCompleted = readBoolStatus("Status (1 = Done, 0 = Not Done): ");

    list.instsk(id, title, priority, isCompleted);
    cout << "Task added successfully.\n";
}

void handleEditTask(LinkedList& list) {
    cout << "\n--- Edit Task ---\n";
    if (list.getHead() == nullptr) {
        cout << "No tasks available to edit.\n";
        return;
    }

    int id = readInt("Enter Task ID to edit: ");
    Node* target = list.srchtsk(id);
    if (target == nullptr) {
        cout << "Task with ID " << id << " not found.\n";
        return;
    }

    cout << "Current details -> ";
    printSingleTask(target->data);

    string newTitle = readLine("Enter New Title: ");
    int newPriority = readPriority("Enter New Priority: ");
    bool newStatus = readBoolStatus("New Status (1 = Done, 0 = Not Done): ");

    if (list.edttsk(id, newTitle, newPriority, newStatus)) {
        cout << "Task updated successfully.\n";
    } else {
        cout << "Failed to update task.\n";
    }
}

void handleDeleteTask(LinkedList& list, Stack& undoStack) {
    cout << "\n--- Delete Task ---\n";
    if (list.getHead() == nullptr) {
        cout << "List is empty. Nothing to delete.\n";
        return;
    }

    int id = readInt("Enter Task ID to delete: ");
    if (list.deltsk(id, undoStack)) {
        cout << "Task deleted and pushed to Undo Stack.\n";
    } else {
        cout << "Task with ID " << id << " not found.\n";
    }
}

void handlePrintTasks(LinkedList& list, PriorityQueue& pq) {
    cout << "\n--- Print Tasks ---\n";
    cout << "1. Normal Order (Linked List)\n";
    cout << "2. By Priority (Max-Heap)\n";
    int option = readInt("Choose print mode: ");

    cout << "\n";
    if (option == 1) {
        list.prntsks();
    } else if (option == 2) {
        pq.printByPriority(list.getHead());
    } else {
        cout << "Invalid print option.\n";
    }
}

void handleSearchTask(LinkedList& list) {
    cout << "\n--- Search Task ---\n";
    if (list.getHead() == nullptr) {
        cout << "No tasks stored in the list.\n";
        return;
    }

    cout << "1. Search by ID\n";
    cout << "2. Search by Title\n";
    int option = readInt("Choose search mode: ");

    Node* found = nullptr;
    if (option == 1) {
        int id = readInt("Enter Task ID: ");
        found = list.srchtsk(id);
    } else if (option == 2) {
        string title = readLine("Enter exact Task Title: ");
        found = list.srchtskTitle(title);
    } else {
        cout << "Invalid search option.\n";
        return;
    }

    if (found != nullptr) {
        cout << "Task found -> ";
        printSingleTask(found->data);
    } else {
        cout << "Task not found.\n";
    }
}

void handleUndoDelete(LinkedList& list, Stack& undoStack) {
    cout << "\n--- Undo Last Delete ---\n";
    if (undoStack.isEmpty()) {
        cout << "Undo stack is empty. No deleted tasks to restore.\n";
        return;
    }

    Task restored;
    if (undoStack.pop(restored)) {
        if (isDuplicateId(list, restored.id)) {
            cout << "Cannot restore: a task with ID " << restored.id << " already exists.\n";
            return;
        }
        list.instsk(restored.id, restored.title, restored.priority, restored.isCompleted);
        cout << "Restored task -> ";
        printSingleTask(restored);
    }
}

void showMenu() {
    cout << "\n====================================\n";
    cout << "        TO-DO LIST MANAGER          \n";
    cout << "====================================\n";
    cout << "1. Add Task\n";
    cout << "2. Edit Task\n";
    cout << "3. Delete Task\n";
    cout << "4. Print Tasks (Normal / Priority)\n";
    cout << "5. Search Task\n";
    cout << "6. Undo Last Delete\n";
    cout << "7. Save & Exit\n";
    cout << "====================================\n";
}

int main() {
    LinkedList taskList;
    Stack deletedStack;
    PriorityQueue priorityQueue;

    if (loadFromFile(taskList, DATA_FILE)) {
        cout << "Loaded existing tasks from '" << DATA_FILE << "'.\n";
    } else {
        cout << "No existing '" << DATA_FILE << "' found. Starting with an empty list.\n";
    }

    bool running = true;
    while (running) {
        showMenu();
        int choice = readInt("Select an option (1-7): ");

        switch (choice) {
            case 1:
                handleAddTask(taskList);
                break;
            case 2:
                handleEditTask(taskList);
                break;
            case 3:
                handleDeleteTask(taskList, deletedStack);
                break;
            case 4:
                handlePrintTasks(taskList, priorityQueue);
                break;
            case 5:
                handleSearchTask(taskList);
                break;
            case 6:
                handleUndoDelete(taskList, deletedStack);
                break;
            case 7:
                if (saveToFile(taskList.getHead(), DATA_FILE)) {
                    cout << "Tasks saved to '" << DATA_FILE << "'. Exiting...\n";
                } else {
                    cout << "Warning: Could not save tasks to '" << DATA_FILE << "'.\n";
                }
                running = false;
                break;
            default:
                cout << "Invalid choice. Please select a number between 1 and 7.\n";
                break;
        }
    }

    return 0;
}
