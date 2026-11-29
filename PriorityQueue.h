// task 2 by Mohammed Ayed Alharbi- 451110260
#pragma once
#include <iostream>
#include <string>
#include "LinkedList.h"
using namespace std;
class PriorityQueue {
private:
    Task heap[100];
    int size;
    int capacity;

    int parent(int i) {
        return (i - 1) / 2;
    }

    int leftChild(int i){
        return 2* i + 1;
    }

    int rightChild(int i) {
        return 2 * i + 2;
    }

    void heapifyUp(int i){
        while (i > 0 && heap[parent(i)].priority < heap[i].priority){
          Task temp = heap[i];
			heap[i] = heap[parent(i)];
			heap[parent(i)] = temp;
			i = parent(i);
		}
	}

	void heapifyDown(int i) {
		int maxIndex = i;
		int left = leftChild(i);
		int right = rightChild(i);

		if (left < size && heap[left].priority > heap[maxIndex].priority) {
			maxIndex = left;
		}

		if (right < size && heap[right].priority > heap[maxIndex].priority) {
			maxIndex = right;
		}

		if (i != maxIndex) {
			Task temp = heap[i];
			heap[i] = heap[maxIndex];
			heap[maxIndex] = temp;
			heapifyDown(maxIndex);
		}
	}

public:
	PriorityQueue() {
		size = 0;
		capacity = 100;
	}

	bool isEmpty() {
		return size == 0;
	}

	void insert(Task t) {
		if (size == capacity) {
			cout << "Priority queue is full\n";
			return;
		}
		heap[size] = t;
		heapifyUp(size);
		size++;
	}

	Task extractMax() {
		if (isEmpty()) {
			cout << "Priority queue is empty\n";
			Task emptyTask = { -1, "", -1, false };
			return emptyTask;
		}

		Task root = heap[0];
		heap[0] = heap[size - 1];
		size--;
		heapifyDown(0);

		return root;
	}

	Task peek() {
		if (isEmpty()) {
			cout << "Priority queue is empty\n";
			Task emptyTask = { -1, "", -1, false };
			return emptyTask;
		}
		return heap[0];
	}

	void printByPriority(Node* head) {
		if (head == NULL) {
			cout << "No tasks\n";
			return;
		}

		PriorityQueue tempPQ;
		Node* p = head;
		while (p != NULL) {
			tempPQ.insert(p->data);
			p = p->next;
		}

		while (!tempPQ.isEmpty()) {
			Task t = tempPQ.extractMax();
			cout << t.id << " | " << t.title << " | " << t.priority << " | ";
			if (t.isCompleted) cout << "Done\n";
			else cout << "Not Done\n";
		}
	}
};  