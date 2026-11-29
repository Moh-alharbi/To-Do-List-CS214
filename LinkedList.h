//task 1 by أحمد شلبي - 441111775
#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Task {
	int id;
	string title;
	int priority;
	bool isCompleted;
};

struct Node {
	Task data;
	Node* next;
};

class Stack {
public:
	void push(Task t);
};

class LinkedList {
private:
	Node* head;
	int sz;

public:
	LinkedList() {
		head = NULL;
		sz = 0;
	}

	~LinkedList() {
		Node* p = head;
		while (p != NULL) {
			Node* nxt = p->next;
			delete p;
			p = nxt;
		}
	}

	void instsk(int id, string title, int priority, bool isCompleted) {
		Task t;
		t.id = id;
		t.title = title;
		t.priority = priority;
		t.isCompleted = isCompleted;

		Node* n = new Node;
		n->data = t;
		n->next = head;
		head = n;
		sz++;
	}

	bool deltsk(int id, Stack& st) {
		if (head == NULL) return false;

		if (head->data.id == id) {
			Node* p = head;
			st.push(p->data);
			head = head->next;
			delete p;
			sz--;
			return true;
		}

		Node* prev = head;
		Node* cur = head->next;
		while (cur != NULL) {
			if (cur->data.id == id) {
				st.push(cur->data);
				prev->next = cur->next;
				delete cur;
				sz--;
				return true;
			}
			prev = cur;
			cur = cur->next;
		}
		return false;
	}

	bool edttsk(int id, string newTitle, int newPriority, bool newStatus) {
		Node* p = head;
		while (p != NULL) {
			if (p->data.id == id) {
				p->data.title = newTitle;
				p->data.priority = newPriority;
				p->data.isCompleted = newStatus;
				return true;
			}
			p = p->next;
		}
		return false;
	}

	Node* srchtsk(int id) {
		Node* p = head;
		while (p != NULL) {
			if (p->data.id == id) return p;
			p = p->next;
		}
		return NULL;
	}

	Node* srchtskTitle(string title) {
		Node* p = head;
		while (p != NULL) {
			if (p->data.title == title) return p;
			p = p->next;
		}
		return NULL;
	}

	void prntsks() {
		if (head == NULL) {
			cout << "No tasks\n";
			return;
		}
		Node* p = head;
		while (p != NULL) {
			cout << p->data.id << " | " << p->data.title << " | " << p->data.priority << " | ";
			if (p->data.isCompleted) cout << "Done\n";
			else cout << "Not Done\n";
			p = p->next;
		}
	}

	Node* getHead() {
		return head;
	}

	int getSize() {
		return sz;
	}
};
