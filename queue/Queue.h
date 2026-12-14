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
		pMem = new T[memSize];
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
	~Queue() { delete[] pMem; }
	Queue<T>& operator=(const Queue<T>& obj) {
		if (this != &obj) {
			if (memSize != obj.memSize) {
				delete[] pMem;
				memSize = obj.memSize;
				pMem = new T[memSize];
			}
			head = obj.head;
			tail = obj.tail;
			size = obj.size;
			for (int i = 0; i < memSize; i++) {
				pMem[i] = obj.pMem[i];
			}
		}
		return *this;
	}
	T& front() { return pMem[head]; }
	const T& front() const { return pMem[head]; }
	T& back() { return pMem[tail]; }
	const T& back() const { return pMem[tail]; }
	T& at(int index) { return pMem[(head + index) % memSize]; }
	const T& at(int index) const { return pMem[(head + index) % memSize]; }
	void clear() { head = 0; tail = -1; size = 0; }
	int getSize() const { return size; }
	int getCapacity() const { return memSize; }
	void push(const T& el) {
		if (isFull()) throw "Очередь заполнена";
		if (tail == memSize - 1) tail = -1;
		tail++;
		pMem[tail] = el;
		size++;
	}
	T pop() {
		if (isEmpty()) throw "Очередь пуста";
		T temp = pMem[head];
		if (head == memSize - 1) head = -1;
		head++;
		size--;
		return temp;
	}
	bool operator==(const Queue<T>& obj) const {
		if (memSize != obj.memSize || size != obj.size) return false;
		if (tail < head) {
			for (int i = 0; i <= tail; i++)
				if (pMem[i] != obj.pMem[i]) return false;
			for (int i = head; i < memSize; i++)
				if (pMem[i] != obj.pMem[i]) return false;
		}
		else {
			for (int i = head; i <= tail; i++)
				if (pMem[i] != obj.pMem[i]) return false;
		}
		return false;
	}
	bool operator!=(const Queue<T>& obj) const {
		return !(*this == obj);
	}
	bool isFull() { return size == memSize; }
	bool isEmpty() { return !size; }
};

#endif //QUEUE_H