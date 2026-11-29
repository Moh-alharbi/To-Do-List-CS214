#include <iostream>
#include "Task.h"
#include "Stack.h"
#include "LinkedList.h"
#include "PriorityQueue.h"
#include "FileManager.h"

using namespace std;

int main() {
    LinkedList list;
    Stack st;
    PriorityQueue pq;

    cout << "=== 1. Test Empty List & Stack ===\n";
    list.prntsks();
    cout << "Stack empty? " << (st.isEmpty() ? "Yes" : "No") << "\n";
    Task dummy;
    cout << "Pop on empty stack: " << (st.pop(dummy) ? "True" : "False") << "\n";

    cout << "\n=== 2. Test Insert & Print ===\n";
    list.instsk(1, "Study CS214", 2, false);
    list.instsk(2, "Submit Project", 5, false);
    list.instsk(3, "Workout", 1, true);
    list.prntsks();
    cout << "Size: " << list.getSize() << "\n";

    cout << "\n=== 3. Test Search & Edit ===\n";
    Node* found = list.srchtsk(2);
    cout << "Search ID 2: " << (found ? found->data.title : "Not Found") << "\n";
    cout << "Edit ID 1: " << (list.edttsk(1, "Study C++", 4, true) ? "Updated" : "Failed") << "\n";
    list.prntsks();

    cout << "\n=== 4. Test PriorityQueue (Max-Heap) ===\n";
    cout << "Peek top priority: " << pq.peek().title << "\n";
    cout << "Print by priority:\n";
    pq.printByPriority(list.getHead());

    cout << "\n=== 5. Test Delete & Undo Stack ===\n";
    cout << "Delete ID 2: " << (list.deltsk(2, st) ? "Deleted" : "Failed") << "\n";
    cout << "Stack empty after delete? " << (st.isEmpty() ? "Yes" : "No") << "\n";
    Task restored;
    if (st.pop(restored)) {
        list.instsk(restored.id, restored.title, restored.priority, restored.isCompleted);
        cout << "Restored task ID: " << restored.id << "\n";
    }
    list.prntsks();

    cout << "\n=== 6. Test FileManager (save & load) ===\n";
    cout << "Save to file: " << (saveToFile(list.getHead(), "tasks.txt") ? "Success" : "Failed") << "\n";
    LinkedList loadedList;
    cout << "Load from file: " << (loadFromFile(loadedList, "tasks.txt") ? "Success" : "Failed") << "\n";
    cout << "Loaded tasks:\n";
    loadedList.prntsks();

    return 0;
}
