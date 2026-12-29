#pragma once
#include <iostream>

class Node {
public:
	int data;
	Node* next;

	Node(int data) {
		this->data = data;
		this->next = nullptr;
	}
	void print() {
		std::cout << data << std::endl;
	}
};

class Queue {
public:
	Node* front;
	Node* back;
	int size;

	Queue(Node& node) {
		front = &node;
		back = &node;
		size = 1;
	}

	void enqueue(Node& node) {
		if (isEmpty()) {
			front = &node;
			back = &node;
			size = 1;
			return;
		}
		back->next = &node;
		back = &node;
		size++;
	}

	Node* dequeue() {
		Node* temp = front;
		front = front->next;
		temp->next = nullptr;
		size--;
		return temp;
	}

	Node* getFront() {
		return front;
	}

	Node* getBack() {
		return back;
	}

	bool isEmpty() {
		return size == 0;
	}

	void popN(int n) {
		if (n > size) {
			n = size;
		}
		for (int i = 0; i < n; i++) {
			(dequeue())->~Node();
		}
	}

	int getSize() {
		return size;
	}

	double getAverage() {
		if (isEmpty()) {
			return 0;
		}
		Node* temp = front;
		int sum = 0;
		while (temp != nullptr) {
			sum += temp->data;
			temp = temp->next;
		}
		return (sum*1.0) / size;
	}

	void print() {
		if (isEmpty()) {
			std::cout << std::endl;
			return;
		}
		Node* temp = front;
		do {
			std::cout << temp->data << ",";
			temp = temp->next;
		} while (temp != nullptr);
		std::cout << std::endl;
	}
};