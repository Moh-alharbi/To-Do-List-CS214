#include <iostream>
#include <string>
#include <limits>

using namespace std;

struct Task {
    int id;
    string title;
    int priority;
    bool isCompleted;
};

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

void printSingleTask(const Task& t) {
    cout << "ID: " << t.id
         << " | Title: " << t.title
         << " | Priority: " << t.priority
         << " | Status: " << (t.isCompleted ? "Done" : "Not Done") << "\n";
}

void handleAddTask(int& nextAutoId) {
    cout << "\n--- Add Task ---\n";
    int mode = readInt("ID mode (1 = Auto, 2 = Manual): ");
    int id = (mode == 2) ? readInt("Enter Task ID: ") : nextAutoId++;
    if (id <= 0) {
        cout << "ID must be positive.\n";
        return;
    }
    if (id >= nextAutoId) {
        nextAutoId = id + 1;
    }

    Task t;
    t.id = id;
    t.title = readLine("Enter Task Title: ");
    t.priority = readPriority("Enter Priority: ");
    t.isCompleted = readBoolStatus("Status (1 = Done, 0 = Not Done): ");

    cout << "Task prepared: ";
    printSingleTask(t);
}

void handleEditTask() {
    cout << "\n--- Edit Task ---\n";
    int id = readInt("Enter Task ID to edit: ");
    string title = readLine("Enter New Title: ");
    int priority = readPriority("Enter New Priority: ");
    bool status = readBoolStatus("New Status (1 = Done, 0 = Not Done): ");
    cout << "Edit request received for ID " << id << " (" << title
         << ", priority " << priority << ", " << (status ? "Done" : "Not Done") << ").\n";
}

void handleDeleteTask() {
    cout << "\n--- Delete Task ---\n";
    int id = readInt("Enter Task ID to delete: ");
    cout << "Delete request received for ID " << id << ".\n";
}

void handlePrintTasks() {
    cout << "\n--- Print Tasks ---\n";
    cout << "1. Normal Order\n";
    cout << "2. By Priority\n";
    int option = readInt("Choose print mode: ");
    if (option == 1) {
        cout << "Printing tasks in normal order...\n";
    } else if (option == 2) {
        cout << "Printing tasks by priority...\n";
    } else {
        cout << "Invalid print option.\n";
    }
}

void handleSearchTask() {
    cout << "\n--- Search Task ---\n";
    cout << "1. Search by ID\n";
    cout << "2. Search by Title\n";
    int option = readInt("Choose search mode: ");
    if (option == 1) {
        int id = readInt("Enter Task ID: ");
        cout << "Searching by ID: " << id << "\n";
    } else if (option == 2) {
        string title = readLine("Enter Task Title: ");
        cout << "Searching by Title: " << title << "\n";
    } else {
        cout << "Invalid search option.\n";
    }
}

void handleUndoDelete() {
    cout << "\n--- Undo Last Delete ---\n";
    cout << "Undo request triggered.\n";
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
    cout << "Starting To-Do List application...\n";
    int nextAutoId = 1;
    bool running = true;

    while (running) {
        showMenu();
        int choice = readInt("Select an option (1-7): ");

        switch (choice) {
            case 1:
                handleAddTask(nextAutoId);
                break;
            case 2:
                handleEditTask();
                break;
            case 3:
                handleDeleteTask();
                break;
            case 4:
                handlePrintTasks();
                break;
            case 5:
                handleSearchTask();
                break;
            case 6:
                handleUndoDelete();
                break;
            case 7:
                cout << "Saving data and exiting...\n";
                running = false;
                break;
            default:
                cout << "Invalid choice. Please enter a number from 1 to 7.\n";
                break;
        }
    }

    return 0;
}
