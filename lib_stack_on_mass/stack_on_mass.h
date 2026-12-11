// Copyright 2026 Fomin Egor

#ifndef LIB_STACK_ON_MASS_STACK_ON_MASS_H_
#define LIB_STACK_ON_MASS_STACK_ON_MASS_H_

#include <cstddef>
#include <stdexcept>

template<typename T>
class StackOnMass {
 private:
    T* _data;
    size_t _size, _top;

 public:
    explicit StackOnMass(size_t);
    StackOnMass(const StackOnMass&);
    ~StackOnMass();

    void push(const T&);
    T pop();
    T& top();

    bool is_empty() const noexcept;
    bool is_full() const noexcept;
};

template<typename T>
StackOnMass<T>::StackOnMass(size_t size) {
    this->_size = size;
    _data = new T[size];
    this->_top = -1;
}

template<typename T>
StackOnMass<T>::StackOnMass(const StackOnMass& other) {
    _size = other._size;

    _data = new T[_size];
    for (size_t i = 0; i < _size; i++) {
        _data[i] = other._data[i];
    }

    _top = other._top;
}

template<typename T>
StackOnMass<T>::~StackOnMass() {
    delete[] _data;
    _size = 0;
    _data = nullptr;
    _top = 0;
}

template<typename T>
void StackOnMass<T>::push(const T& el) {
    if (is_full()) {
        throw std::invalid_argument("Stack is full!");
    }

    _top++;
    _data[_top] = el;
}

template<typename T>
T StackOnMass<T>::pop() {
    if (is_empty()) {
        throw std::invalid_argument("Stack is empty!");
    }
    T poped = _data[_top];
    _top--;
    return poped;
}

template<typename T>
T& StackOnMass<T>::top() {
    if (is_empty()) {
        throw std::invalid_argument("Stack is empty!");
    }
    return _data[_top];
}

template<typename T>
bool StackOnMass<T>::is_empty() const noexcept {
    if (_top == static_cast<size_t>(-1)) {
        return true;
    }
    return false;
}

template<typename T>
bool StackOnMass<T>::is_full() const noexcept {
    if (_top == _size - 1) {
        return true;
    }
    return false;
}

#endif  // LIB_STACK_ON_MASS_STACK_ON_MASS_H_
