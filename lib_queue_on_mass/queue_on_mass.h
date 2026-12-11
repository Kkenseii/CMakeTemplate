// Copyright 2026 Fomin Egor

#ifndef LIB_QUEUE_ON_MASS_QUEUE_ON_MASS_H_
#define LIB_QUEUE_ON_MASS_QUEUE_ON_MASS_H_

#include <cstddef>
#include <stdexcept>

template<typename T>
class QueueOnMass {
 private:
    T* _data;
    size_t _size, _head, _count;

 public:
    explicit QueueOnMass(size_t);
    QueueOnMass(const QueueOnMass&);
    ~QueueOnMass();

    void push(const T&);
    T pop();
    T& front();
    T& back();

    bool is_empty() const noexcept;
    bool is_full() const noexcept;
};

template<typename T>
QueueOnMass<T>::QueueOnMass(size_t size) {
    _size = size;
    _data = new T[size];
    _head = 0;
    _count = 0;
}

template<typename T>
QueueOnMass<T>::QueueOnMass(const QueueOnMass& other) {
    _size = other._size;
    _data = new T[_size];
    for (size_t i = 0; i < _size; i++) {
        _data[i] = other._data[i];
    }
    _head = other._head;
    _count = other._count;
}

template<typename T>
QueueOnMass<T>::~QueueOnMass() {
    delete[] _data;
    _data = nullptr;
    _size = 0;
    _head = 0;
    _count = 0;
}

template<typename T>
void QueueOnMass<T>::push(const T& el) {
    if (is_full()) {
        throw std::invalid_argument("Queue is full!");
    }

    _data[(_head + _count) % _size] = el;
    _count++;
}

template<typename T>
T QueueOnMass<T>::pop() {
    if (is_empty()) {
        throw std::invalid_argument("Queue is empty!");
    }
    T poped = _data[_head];
    _head = (_head + 1) % _size;
    _count--;
    return poped;
}

template<typename T>
T& QueueOnMass<T>::front() {
    if (is_empty()) {
        throw std::invalid_argument("Queue is empty!");
    }
    return _data[_head];
}

template<typename T>
T& QueueOnMass<T>::back() {
    if (is_empty()) {
        throw std::invalid_argument("Queue is empty!");
    }
    return _data[(_head + _count - 1) % _size];
}

template<typename T>
bool QueueOnMass<T>::is_empty() const noexcept {
    return _count == 0;
}

template<typename T>
bool QueueOnMass<T>::is_full() const noexcept {
    return _count == _size;
}

#endif  // LIB_QUEUE_ON_MASS_QUEUE_ON_MASS_H_
