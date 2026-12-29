#include <iostream>;
#pragma once
struct Coordinate {
public:
	int x;
	int y;

	Coordinate() {
		this->x = 0;
		this->y = 0;
	}

	Coordinate(int x, int y) {
		this->x = x;
		this->y = y;
	}

};

template <class N>
class Node {
public:
	N data;
	Node<N>* next;
	Node<N>* previous;

	Node(N data) {
		this->data = data;
		this->next = nullptr;
		this->previous = nullptr;
	}
	void print() {
		std::cout << data << std::endl;
	}
};

template <class N>
class SLL {
	Node<N>* head;
	Node<N>* index;

public:
	SLL(Node<N> &node) {
		head = &node;
		index = &node;
	}

	Node<N> getCurrent() {
		return *index;
	}

	Node<N> getLast() {
		index = head;
		while (index->next != nullptr) {
			index = index->next;
		}
		return *index;
	}

	Node<N> getFirst() {
		return *head;
	}

	void insertAfter(Node<N> &prevNode, Node<N> newNode) {
		index = head;
		while (index != &prevNode) {
			index = index->next;
		}
		newNode.next = index->next;
		index->next = &newNode;
		index = &newNode;
	}

	void pushBack(Node<N> &newNode) {
		while (index->next != nullptr) {
			index = index->next;
		}
		index->next = &newNode;
		newNode.next = nullptr;
		index = head;
	}

	void pushFront(Node<N> &newNode) {
		newNode.next = head;
		head = &newNode;
		index = head;
	}

	void deleteCurrent() {
		if (index == head) {
			Node<N> *temp = head;
			head = head->next;
			index = head;
			return;
		}
		Node<N>* targetNode = index;
		index = head;
		while (index->next != targetNode) {
			index = index->next;
		}
		index->next = targetNode->next;
		index = targetNode->next;

	}

	Node<N> popBack() {
		while (index->next->next != nullptr) {
			index = index->next;
		}
		Node<N>* temp = index->next;
		index->next = nullptr;
		return *temp;
	}

	Node<N> popFront() {
		Node<N> temp = *head;
		head = head->next;
		index = head;
		return temp;
	}

	void print() {
		Node<N>* temp = index;
		index = head;
		while (index != nullptr) {
			(*index).print();
			index = index->next;
		}
		index = temp;
	}
};

template <class N>
class DLL {
	Node<N>* head;
	Node<N>* index;
	Node<N>* tail;

public:
	DLL(Node<N> &node) {
		head = &node;
		index = &node;
		tail = &node;
	}

	Node<N> getCurrent() {
		return *index;
	}

	Node<N> getLast() {
		return *tail;
	}

	Node<N> getFirst() {
		return *head;
	}

	void insertAfter(Node<N> &prevNode, Node<N> newNode) {
		index = head;
		while (index != &prevNode) {
			index = index->next;
		}
		newNode.next = index->next;
		newNode.previous = index;
		index->next->previous = &newNode;
		index->next = &newNode;
		index = &newNode;
	}

	void pushBack(Node<N> &newNode) {
		newNode.previous = tail;
		tail->next = &newNode;
		tail = &newNode;
		index = tail;
	}

	void pushFront(Node<N> &newNode) {
		newNode.next = head;
		head->previous = &newNode;
		head = &newNode;
		index = head;
	}

	void deleteCurrent() {
		if (index == head) {
			index = index->next;
			head = index;
			index->previous = nullptr;
			return;
		}
		index = index->previous;
		Node<N> *temp = index->next;
		index->next = index->next->next;
		index->next->next->previous = index;
		index = index->next;
	}

	Node<N> popBack() {
		Node<N>* temp = tail;
		tail = tail->previous;
		tail->next = nullptr;
		return *temp;
	}

	Node<N> popFront() {
		Node<N>* temp = head;
		head = head->next;
		head->previous = nullptr;
		return *temp;
	}

	void print() {
		Node<N>* temp = index;
		index = head;
		while (index != nullptr) {
			(*index).print();
			index = index->next;
		}
		index = temp;
	}
};

template <class N>
class Queue {
public:
	Node<N>* front;
	Node<N>* back;
	int size;

	Queue(Node<N>& node) {
		front = &node;
		back = &node;
		size = 1;
	}

	void enqueue(Node<N>& node) {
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

	Node<N>* dequeue() {
		Node<N>* temp = front;
		front = front->next;
		temp->next = nullptr;
		size--;
		return temp;
	}

	Node<N>* getFront() {
		return front;
	}

	Node<N>* getBack() {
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
			(dequeue())->~Node<N>();
		}
	}

	int getSize() {
		return size;
	}

	double getAverage() {
		if (isEmpty()) {
			return 0;
		}
		Node<N>* temp = front;
		int sum = 0;
		while (temp != nullptr) {
			sum += temp->data;
			temp = temp->next;
		}
		return (sum * 1.0) / size;
	}

	void print() {
		if (isEmpty()) {
			std::cout << std::endl;
			return;
		}
		Node<N>* temp = front;
		do {
			std::cout << temp->data << ",";
			temp = temp->next;
		} while (temp != nullptr);
		std::cout << std::endl;
	}
};

template <class N>
class Stack
{
public:
	Node<N>* top;
	int size;

	Stack(Node<N>& node) {
		top = &node;
		size = 1;
	}

	void push(Node<N>& node) {
		node.next = top;
		top = &node;
		size++;
	}

	Node<N>* pop() {
		Node<N>* temp = top;
		top = top->next;
		temp->next = nullptr;
		size--;
		return temp;
	}

	Node<N>* peek() {
		return top;
	}

	bool isEmpty() {
		return (size == 0);
	}

	void popN(int n) {
		if (n > size) {
			n = size;
		}
		for (int i = 0; i < n; i++) {
			(pop())->~Node();
		}
	}

	void print() {
		if (isEmpty()) {
			std::cout << std::endl;
			return;
		}
		Node<N>* temp = top;
		do {
			std::cout << temp->data << ",";
			temp = temp->next;
		} while (temp != nullptr);
		std::cout << std::endl;
	}

	int getSize() {
		return size;
	}
};