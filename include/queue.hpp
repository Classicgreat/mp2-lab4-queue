#pragma once

#include <stdexcept>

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
      : MaxSize(q.MaxSize), size(q.size), head(0), tail(q.size - 1) {
    arr = new T[q.MaxSize];
    for (int i = 0; i < size; ++i) {
      if (head + i < MaxSize && head + i >= 0) {
        arr[i] = q.arr[head + i];
      } else if (head + i >= MaxSize) {
        arr[i] = q.arr[head + i - MaxSize];
      } else {
        arr[i] = q.arr[head + i + MaxSize];
      }
    }
  }
  ~Queue() { delete[] arr; }

  Queue& operator=(const Queue &q) {
    if (this != &q) {
      delete[] arr;

      size = q.size;
      MaxSize = q.MaxSize;
      head = 0;
      tail = q.size - 1;
      arr = new T[q.MaxSize];
      for (int i = 0; i < size; ++i) {
        if (head + i < MaxSize && head + i >= 0) {
          arr[i] = q.arr[head + i];
        } else if (head + i >= MaxSize) {
          arr[i] = q.arr[head + i - MaxSize];
        } else {
          arr[i] = q.arr[head + i + MaxSize];
        }
      }
    }
    return (*this);
  }

  bool isEmpty() const { return !size; }
  bool isFull() const { return size == MaxSize; }
  T front() const {
    if (isEmpty())
      throw std::out_of_range("Queue is empty");
    return arr[head];
  }
  T back() const {
    if (isEmpty())
      throw std::out_of_range("Queue is empty");
    return arr[tail];
  }

  T pop() {
    if (isEmpty())
      throw std::out_of_range("Queue is empty");
    T res = arr[head];
    if (head == MaxSize - 1)
      head = -1;
    head++;
    size--;
    return res;
  }

  void push(const T elem) {
    if (isFull())
      throw std::out_of_range("Queue is full");
    if (tail == MaxSize - 1)
      tail = -1;
    tail++;
    arr[tail] = elem;
    size++;
  }

  int getSize() const { return size; }
  int getMaxSize() const { return MaxSize; }
};