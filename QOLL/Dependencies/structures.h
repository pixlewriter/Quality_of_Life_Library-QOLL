#pragma once
#include <iostream>
#include <stdexcept>

namespace QOLL {
	struct Coordinate {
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

		Node(const N& data) : data(data), next(nullptr), previous(nullptr) {}

		void print() const {
			std::cout << data << std::endl;
		}
	};

	// Singly linked list
	template <class N>
	class SLL {
		Node<N>* head;
		Node<N>* index;

	public:
		SLL() : head(nullptr), index(nullptr) {}

		SLL(const N& data) : SLL() {
			pushBack(data);
		}

		~SLL() {
			while (!isEmpty()) {
				popFront();
			}
		}

		SLL(const SLL&) = delete;
		SLL& operator=(const SLL&) = delete;

		bool isEmpty() const {
			return head == nullptr;
		}

		N& getCurrent() {
			requireNotEmpty();
			return index->data;
		}

		N& getLast() {
			requireNotEmpty();
			while (index->next != nullptr) {
				index = index->next;
			}
			return index->data;
		}

		N& getFirst() {
			requireNotEmpty();
			return head->data;
		}

		bool insertAfter(const N& target, const N& data) {
			Node<N>* spot = head;
			while (spot != nullptr && !(spot->data == target)) {
				spot = spot->next;
			}
			if (spot == nullptr) {
				return false;
			}
			Node<N>* node = new Node<N>(data);
			node->next = spot->next;
			spot->next = node;
			index = node;
			return true;
		}

		void pushBack(const N& data) {
			Node<N>* node = new Node<N>(data);
			if (isEmpty()) {
				head = node;
			}
			else {
				Node<N>* last = head;
				while (last->next != nullptr) {
					last = last->next;
				}
				last->next = node;
			}
			index = head;
		}

		void pushFront(const N& data) {
			Node<N>* node = new Node<N>(data);
			node->next = head;
			head = node;
			index = head;
		}


		void deleteCurrent() {
			requireNotEmpty();
			if (index == head) {
				popFront();
				return;
			}
			Node<N>* target = index;
			Node<N>* before = head;
			while (before->next != target) {
				before = before->next;
			}
			before->next = target->next;
			index = (target->next != nullptr) ? target->next : before;
			delete target;
		}

		N popBack() {
			requireNotEmpty();
			if (head->next == nullptr) {
				return popFront();
			}
			Node<N>* before = head;
			while (before->next->next != nullptr) {
				before = before->next;
			}
			N data = before->next->data;
			delete before->next;
			before->next = nullptr;
			index = before;
			return data;
		}

		N popFront() {
			requireNotEmpty();
			Node<N>* temp = head;
			N data = temp->data;
			head = head->next;
			index = head;
			delete temp;
			return data;
		}

		void print() const {
			for (Node<N>* node = head; node != nullptr; node = node->next) {
				node->print();
			}
		}

	private:
		void requireNotEmpty() const {
			if (isEmpty()) {
				throw std::out_of_range("SLL is empty");
			}
		}
	};

	//double linked list
	template <class N>
	class DLL {
		Node<N>* head;
		Node<N>* index;
		Node<N>* tail;

	public:
		DLL() : head(nullptr), index(nullptr), tail(nullptr) {}

		DLL(const N& data) : DLL() {
			pushBack(data);
		}

		~DLL() {
			while (!isEmpty()) {
				popFront();
			}
		}

		DLL(const DLL&) = delete;
		DLL& operator=(const DLL&) = delete;

		bool isEmpty() const {
			return head == nullptr;
		}

		N& getCurrent() {
			requireNotEmpty();
			return index->data;
		}

		N& getLast() {
			requireNotEmpty();
			return tail->data;
		}

		N& getFirst() {
			requireNotEmpty();
			return head->data;
		}


		bool insertAfter(const N& target, const N& data) {
			Node<N>* spot = head;
			while (spot != nullptr && !(spot->data == target)) {
				spot = spot->next;
			}
			if (spot == nullptr) {
				return false;
			}
			if (spot == tail) {
				pushBack(data);
				return true;
			}
			Node<N>* node = new Node<N>(data);
			node->next = spot->next;
			node->previous = spot;
			spot->next->previous = node;
			spot->next = node;
			index = node;
			return true;
		}

		void pushBack(const N& data) {
			Node<N>* node = new Node<N>(data);
			if (isEmpty()) {
				head = node;
			}
			else {
				node->previous = tail;
				tail->next = node;
			}
			tail = node;
			index = tail;
		}

		void pushFront(const N& data) {
			Node<N>* node = new Node<N>(data);
			if (isEmpty()) {
				tail = node;
			}
			else {
				node->next = head;
				head->previous = node;
			}
			head = node;
			index = head;
		}


		void deleteCurrent() {
			requireNotEmpty();
			if (index == head) {
				popFront();
				return;
			}
			if (index == tail) {
				popBack();
				return;
			}
			Node<N>* target = index;
			target->previous->next = target->next;
			target->next->previous = target->previous;
			index = target->next;
			delete target;
		}

		N popBack() {
			requireNotEmpty();
			Node<N>* temp = tail;
			N data = temp->data;
			tail = tail->previous;
			if (tail == nullptr) {
				head = nullptr;
			}
			else {
				tail->next = nullptr;
			}
			if (index == temp) {
				index = tail;
			}
			delete temp;
			return data;
		}

		N popFront() {
			requireNotEmpty();
			Node<N>* temp = head;
			N data = temp->data;
			head = head->next;
			if (head == nullptr) {
				tail = nullptr;
			}
			else {
				head->previous = nullptr;
			}
			if (index == temp) {
				index = head;
			}
			delete temp;
			return data;
		}

		void print() const {
			for (Node<N>* node = head; node != nullptr; node = node->next) {
				node->print();
			}
		}

	private:
		void requireNotEmpty() const {
			if (isEmpty()) {
				throw std::out_of_range("DLL is empty");
			}
		}
	};

	template <class N>
	class Queue {
		Node<N>* front;
		Node<N>* back;
		int size;

	public:
		Queue() : front(nullptr), back(nullptr), size(0) {}

		Queue(const N& data) : Queue() {
			enqueue(data);
		}

		~Queue() {
			popN(size);
		}

		Queue(const Queue&) = delete;
		Queue& operator=(const Queue&) = delete;

		void enqueue(const N& data) {
			Node<N>* node = new Node<N>(data);
			if (isEmpty()) {
				front = node;
			}
			else {
				back->next = node;
			}
			back = node;
			size++;
		}

		N dequeue() {
			requireNotEmpty();
			Node<N>* temp = front;
			N data = temp->data;
			front = front->next;
			if (front == nullptr) {
				back = nullptr;
			}
			delete temp;
			size--;
			return data;
		}

		N& getFront() {
			requireNotEmpty();
			return front->data;
		}

		N& getBack() {
			requireNotEmpty();
			return back->data;
		}

		bool isEmpty() const {
			return size == 0;
		}

		void popN(int n) {
			if (n > size) {
				n = size;
			}
			for (int i = 0; i < n; i++) {
				dequeue();
			}
		}

		int getSize() const {
			return size;
		}

		double getAverage() const {
			if (isEmpty()) {
				return 0;
			}
			double sum = 0;
			for (Node<N>* node = front; node != nullptr; node = node->next) {
				sum += node->data;
			}
			return sum / size;
		}

		void print() const {
			for (Node<N>* node = front; node != nullptr; node = node->next) {
				std::cout << node->data << ",";
			}
			std::cout << std::endl;
		}

	private:
		void requireNotEmpty() const {
			if (isEmpty()) {
				throw std::out_of_range("Queue is empty");
			}
		}
	};

	template <class N>
	class Stack {
		Node<N>* top;
		int size;

	public:
		Stack() : top(nullptr), size(0) {}

		Stack(const N& data) : Stack() {
			push(data);
		}

		~Stack() {
			popN(size);
		}

		Stack(const Stack&) = delete;
		Stack& operator=(const Stack&) = delete;

		void push(const N& data) {
			Node<N>* node = new Node<N>(data);
			node->next = top;
			top = node;
			size++;
		}

		N pop() {
			requireNotEmpty();
			Node<N>* temp = top;
			N data = temp->data;
			top = top->next;
			delete temp;
			size--;
			return data;
		}

		N& peek() {
			requireNotEmpty();
			return top->data;
		}

		bool isEmpty() const {
			return size == 0;
		}

		void popN(int n) {
			if (n > size) {
				n = size;
			}
			for (int i = 0; i < n; i++) {
				pop();
			}
		}

		int getSize() const {
			return size;
		}

		void print() const {
			for (Node<N>* node = top; node != nullptr; node = node->next) {
				std::cout << node->data << ",";
			}
			std::cout << std::endl;
		}

	private:
		void requireNotEmpty() const {
			if (isEmpty()) {
				throw std::out_of_range("Stack is empty");
			}
		}
	};
}