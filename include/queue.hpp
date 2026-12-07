#pragma once

template <typename T> class Queue {
  int MaxSize, size, head, tail;
  T *arr;

public:
  Queue(int _MaxSize = 10) : MaxSize(_MaxSize), size(0) {
    arr = new T[MaxSize];
    head = 0;
    tail = -1;
  }
  Queue(const Queue &q)
      : MaxSize(q.MaxSize), size(q.size), head(q.head), tail(q.tail) {
    arr = new T[q.MaxSize];
    for (int i = 0; i < size; ++i) {
      if (head + i < MaxSize && head + i >= 0) {
        arr[head + i] = q.arr[head + i];
      } else if (head + i >= MaxSize) {
        arr[head + i - MaxSize] = q.arr[head + i - MaxSize];
      } else {
        arr[head + i + MaxSize] = q.arr[head + i + MaxSize];
      }
    }
  }

  ~Queue() { delete[] arr; }

  Queue operator=(const Queue &q) {
    if (this != &q) {
      delete[] arr;

      size = q.size;
      MaxSize = q.MaxSize;
      head = q.head;
      tail = q.tail;
      arr = new T[q.MaxSize];
      for (int i = 0; i < size; ++i) {
        if (head + i < MaxSize && head + i >= 0) {
          arr[head + i] = q.arr[head + i];
        } else if (head + i >= MaxSize) {
          arr[head + i - MaxSize] = q.arr[head + i - MaxSize];
        } else {
          arr[head + i + MaxSize] = q.arr[head + i + MaxSize];
        }
      }
    }
    return (*this);
  }

  bool isEmpty() { return !size; }
  bool isFull() { return size == MaxSize; }
  T front() { return arr[head]; }
  T back() { return arr[tail]; }

  T pop() {
    if (isEmpty())
      throw "Queue is empty";
    T res = arr[head];
    if (head == MaxSize - 1)
      head = -1;
    head++;
    size--;
    return res;
  }

  void push(T elem) {
    if (isFull())
      throw "Queue is full";
    if (tail == MaxSize - 1)
      tail = -1;
    tail++;
    arr[tail] = elem;
    size++;
  }
};
