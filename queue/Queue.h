#pragma once
#ifndef QUEUE_H
#define QUEUE_H

template<typename T>
class Queue {
private:
	T* pMem;
	int head;
	int tail;
	int size;
	int memSize;
public:
	Queue(int _memSize) {
		if (_memSize <= 0) throw "Нельзя создать неотрицательную очередь";
		memSize = _memSize;
		size = 0;
		head = 0;
		tail = -1;
		pMem = new T[memSize];
	}
	Queue(const Queue<T>& obj) {
		memSize = obj.memSize;
		size = obj.size;
		head = obj.head;
		tail = obj.tail;
		if (tail < head) {
			for (int i = 0; i <= tail; i++) {
				pMem[i] = obj.pMem[i];
			}
			for (int i = head; i < memSize; i++) {
				pMem[i] = obj.pMem[i];
			}
		}
		else {
			for (int i = head; i <= tail; i++) {
				pMem[i] = obj.pMem[i];
			}
		}
	}
	void push(const T& el) {
		if (tail == memSize - 1) tail = -1;
		tail++;
		pMem[tail] = el;
		size++;
	}
	T& pop() {
		T temp = pMem[head];
		if (head == memSize - 1) head = -1;
		head++;
		size--;
		return temp;
	}
	bool isFull() {return size == memSize}
	bool isEmpty() { return !size; }
};

#endif //QUEUE_H