// Copyright 2026 Fomin Egor

#ifndef LIB_STACK_ON_LIST_STACK_ON_LIST_H_
#define LIB_STACK_ON_LIST_STACK_ON_LIST_H_

#include <cstddef>
#include <stdexcept>

#include "../lib_list/list.h"

template <typename T>
class StackOnMass {
    List<T> _list;
    size_t _capacity;

 public:
    explicit StackOnMass(size_t capacity);

    void push(const T& el);
    T pop();
    T& top();

    bool is_empty() const noexcept;
    bool is_full() const noexcept;
};

template <typename T>
StackOnMass<T>::StackOnMass(size_t capacity) : _list(), _capacity(capacity) {
}

template <typename T>
void StackOnMass<T>::push(const T& el) {
    if (is_full()) {
        throw std::invalid_argument("Stack is full!");
    }
    _list.push_front(el);
}

template <typename T>
T StackOnMass<T>::pop() {
    if (is_empty()) {
        throw std::invalid_argument("Stack is empty!");
    }
    T popped = _list.front();
    _list.pop_front();
    return popped;
}

template <typename T>
T& StackOnMass<T>::top() {
    if (is_empty()) {
        throw std::invalid_argument("Stack is empty!");
    }
    return _list.front();
}

template <typename T>
bool StackOnMass<T>::is_empty() const noexcept {
    return _list.empty();
}

template <typename T>
bool StackOnMass<T>::is_full() const noexcept {
    return _list.size() == _capacity;
}

#endif  // LIB_STACK_ON_LIST_STACK_ON_LIST_H_
