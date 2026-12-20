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
		for (int i = 0; i < size; i++){
			pMem[(head + i) % memSize] = obj.at(i);
		}
	}
	~Queue() { delete[] pMem; }
	Queue<T>& operator=(const Queue<T>& obj) {
		if (this != &obj) {
			T* newMem = new T[obj.memSize];
			for (int i = 0; i < obj.size; i++)
				newMem[(obj.head + i) % obj.memSize] = obj.at(i);
			delete[] pMem;
			pMem = newMem;
			memSize = obj.memSize;
			head = obj.head;
			tail = obj.tail;
			size = obj.size;
		}
		return *this;
	}
	T& front() {
		if (isEmpty()) throw "Очередь пуста";
		return pMem[head];
	}
	const T& front() const {
		if (isEmpty()) throw "Очередь пуста";
		return pMem[head];
	}
	T& back() {
		if (isEmpty()) throw "Очередь пуста";
		return pMem[tail];
	}
	const T& back() const {
		if (isEmpty()) throw "Очередь пуста";
		return pMem[tail];
	}
	T& at(int index) {
		if (index < 0 || index >= size) throw "Индекс вне очереди";
		return pMem[(head + index) % memSize];
	}
	const T& at(int index) const {
		if (index < 0 || index >= size) throw "Индекс вне очереди";
		return pMem[(head + index) % memSize];
	}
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
		if (size != obj.size) return false;
		for (int i = 0; i < size; i++)
			if (at(i) != obj.at(i)) return false;
		return true;
	}
	bool operator!=(const Queue<T>& obj) const {
		return !(*this == obj);
	}
	bool isFull() const { return size == memSize; }
	bool isEmpty() const { return !size; }
};

#endif //QUEUE_H