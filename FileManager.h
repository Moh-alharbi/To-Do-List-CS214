#pragma once
#include <fstream>
#include <string>
#include <limits>
#include "LinkedList.h"

using namespace std;

inline bool saveToFile(Node* head, const string& filename) {
	ofstream out(filename);
	if (!out.is_open()) return false;

	Node* curr = head;
	while (curr != nullptr) {
		out << curr->data.id << "\n"
			<< curr->data.title << "\n"
			<< curr->data.priority << "\n"
			<< curr->data.isCompleted << "\n";
		curr = curr->next;
	}
	out.close();
	return true;
}

inline bool loadFromFile(LinkedList& list, const string& filename) {
	ifstream in(filename);
	if (!in.is_open()) return false;

	Stack temp;  // reverses the order so the list keeps the file order
	Task t;
	while (in >> t.id) {
		in.ignore(numeric_limits<streamsize>::max(), '\n');
		if (!getline(in, t.title)) break;
		if (!(in >> t.priority >> t.isCompleted)) break;
		temp.push(t);
	}
	in.close();

	while (temp.pop(t)) {
		list.instsk(t.id, t.title, t.priority, t.isCompleted);
	}
	return true;
}
