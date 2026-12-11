// Copyright 2026 Fomin Egor

#ifndef LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
#define LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_

#include <cstddef>
#include <stdexcept>

#include "../lib_list/list.h"

template <typename T>
class QueueOnMass {
    List<T> _list;
    size_t _capacity;

 public:
    explicit QueueOnMass(size_t capacity);

    void push(const T& el);
    T pop();
    T& front();
    T& back();

    bool is_empty() const noexcept;
    bool is_full() const noexcept;
};

template <typename T>
QueueOnMass<T>::QueueOnMass(size_t capacity) : _list(), _capacity(capacity) {
}

template <typename T>
void QueueOnMass<T>::push(const T& el) {
    if (is_full()) {
        throw std::invalid_argument("Queue is full!");
    }
    _list.push_back(el);
}

template <typename T>
T QueueOnMass<T>::pop() {
    if (is_empty()) {
        throw std::invalid_argument("Queue is empty!");
    }
    T popped = _list.front();
    _list.pop_front();
    return popped;
}

template <typename T>
T& QueueOnMass<T>::front() {
    if (is_empty()) {
        throw std::invalid_argument("Queue is empty!");
    }
    return _list.front();
}

template <typename T>
T& QueueOnMass<T>::back() {
    if (is_empty()) {
        throw std::invalid_argument("Queue is empty!");
    }
    return _list.back();
}

template <typename T>
bool QueueOnMass<T>::is_empty() const noexcept {
    return _list.empty();
}

template <typename T>
bool QueueOnMass<T>::is_full() const noexcept {
    return _list.size() == _capacity;
}

#endif  // LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
