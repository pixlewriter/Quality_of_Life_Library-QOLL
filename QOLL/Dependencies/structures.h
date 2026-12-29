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