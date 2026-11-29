#pragma once
#include "Task.h"

struct StackNode {
	Task data;
	StackNode* next;
	StackNode(Task t) : data(t), next(nullptr) {}
};

class Stack {
private:
	StackNode* topNode;

public:
	Stack() : topNode(nullptr) {}

	~Stack() {
		while (topNode != nullptr) {
			StackNode* temp = topNode;
			topNode = topNode->next;
			delete temp;
		}
	}

	bool isEmpty() const {
		return topNode == nullptr;
	}

	void push(Task t) {
		StackNode* newNode = new StackNode(t);
		newNode->next = topNode;
		topNode = newNode;
	}

	bool pop(Task& restoredTask) {
		if (isEmpty()) return false;
		StackNode* temp = topNode;
		restoredTask = temp->data;
		topNode = topNode->next;
		delete temp;
		return true;
	}
};