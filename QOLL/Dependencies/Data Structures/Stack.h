#pragma once
#include <iostream>

template <class N>
class Node {
public:
	N data;
	Node<N>* next;

	Node(N data) {
		this->data = data;
		this->next = nullptr;
	}
	void print() {
		std::cout << data << std::endl;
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
		size=1;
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

