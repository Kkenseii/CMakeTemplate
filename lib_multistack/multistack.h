// Copyright 2026 Fomin Egor

#ifndef LIB_MULTISTACK_MULTISTACK_H_
#define LIB_MULTISTACK_MULTISTACK_H_

#include <cstddef>
#include <stdexcept>
#include <vector>

template<typename T>
class MultiStack {
    T* _data;
    size_t _size, _total;
    std::vector<size_t> _left, _cap, _count;

    void check_index(size_t) const;
    void repack(size_t);

public:
    MultiStack(size_t, size_t);
    MultiStack(const MultiStack&);
    ~MultiStack();
    MultiStack& operator=(const MultiStack&);

    void push(size_t, const T&);
    T pop(size_t);
    T& top(size_t);

    size_t stacks_count() const noexcept;
    size_t size() const noexcept;
    size_t count(size_t) const;

    bool is_empty(size_t) const;
    bool is_full() const noexcept;
};

template<typename T>
MultiStack<T>::MultiStack(size_t n, size_t size)
    : _data(nullptr), _size(size), _total(0),
    _left(n), _cap(n), _count(n, 0) {
    if (n == 0) {
        throw std::invalid_argument("Stacks count must be positive!");
    }
    _data = new T[size];
    for (size_t i = 0; i < n; i++) {
        _cap[i] = size / n + (i < size % n ? 1 : 0);
        _left[i] = (i == 0) ? 0 : _left[i - 1] + _cap[i - 1];
    }
}

template<typename T>
MultiStack<T>::MultiStack(const MultiStack& other)
    : _data(new T[other._size]), _size(other._size), _total(other._total),
    _left(other._left), _cap(other._cap), _count(other._count) {
    for (size_t i = 0; i < _size; i++) {
        _data[i] = other._data[i];
    }
}

template<typename T>
MultiStack<T>::~MultiStack() {
    delete[] _data;
    _data = nullptr;
    _size = 0;
    _total = 0;
}

template<typename T>
MultiStack<T>& MultiStack<T>::operator=(const MultiStack& other) {
    if (this != &other) {
        T* new_data = new T[other._size];
        for (size_t i = 0; i < other._size; i++) {
            new_data[i] = other._data[i];
        }
        delete[] _data;
        _data = new_data;
        _size = other._size;
        _total = other._total;
        _left = other._left;
        _cap = other._cap;
        _count = other._count;
    }
    return *this;
}

template<typename T>
void MultiStack<T>::push(size_t index, const T& el) {
    check_index(index);
    if (_count[index] == _cap[index]) {
        if (is_full()) {
            throw std::invalid_argument("MultiStack is full!");
        }
        repack(index);
    }
    _data[_left[index] + _count[index]] = el;
    _count[index]++;
    _total++;
}

template<typename T>
T MultiStack<T>::pop(size_t index) {
    check_index(index);
    if (_count[index] == 0) {
        throw std::invalid_argument("Stack is empty!");
    }
    T poped = _data[_left[index] + _count[index] - 1];
    _count[index]--;
    _total--;
    return poped;
}

template<typename T>
T& MultiStack<T>::top(size_t index) {
    check_index(index);
    if (_count[index] == 0) {
        throw std::invalid_argument("Stack is empty!");
    }
    return _data[_left[index] + _count[index] - 1];
}

template<typename T>
size_t MultiStack<T>::stacks_count() const noexcept {
    return _count.size();
}

template<typename T>
size_t MultiStack<T>::size() const noexcept {
    return _size;
}

template<typename T>
size_t MultiStack<T>::count(size_t index) const {
    check_index(index);
    return _count[index];
}

template<typename T>
bool MultiStack<T>::is_empty(size_t index) const {
    check_index(index);
    return _count[index] == 0;
}

template<typename T>
bool MultiStack<T>::is_full() const noexcept {
    return _total == _size;
}

template<typename T>
void MultiStack<T>::check_index(size_t index) const {
    if (index >= _count.size()) {
        throw std::out_of_range("Wrong stack index!");
    }
}

// Перепаковка: стеку index нужна хотя бы одна свободная ячейка.
// Свободная память (кроме одной ячейки для index) делится между стеками
// пропорционально числу элементов, остаток раздаётся по кругу,
// начиная с index. Затем элементы сдвигаются на новые места.
template<typename T>
void MultiStack<T>::repack(size_t index) {
    size_t n = _count.size();
    size_t spare = _size - _total - 1;

    std::vector<size_t> new_cap(_count);
    size_t given = 0;
    for (size_t i = 0; i < n; i++) {
        size_t extra = (_total > 0) ? spare * _count[i] / _total : spare / n;
        new_cap[i] += extra;
        given += extra;
    }
    for (size_t k = 0; k < spare - given; k++) {
        new_cap[(index + k) % n]++;
    }
    new_cap[index]++;

    std::vector<size_t> new_left(n);
    size_t pos = 0;
    for (size_t i = 0; i < n; i++) {
        new_left[i] = pos;
        pos += new_cap[i];
    }

    // Сначала стеки, которые сдвигаются влево (слева направо),
    for (size_t i = 0; i < n; i++) {
        if (new_left[i] < _left[i]) {
            for (size_t k = 0; k < _count[i]; k++) {
                _data[new_left[i] + k] = _data[_left[i] + k];
            }
        }
    }
    // затем стеки, которые сдвигаются вправо (справа налево).
    for (size_t i = n; i-- > 0;) {
        if (new_left[i] > _left[i]) {
            for (size_t k = _count[i]; k-- > 0;) {
                _data[new_left[i] + k] = _data[_left[i] + k];
            }
        }
    }

    _left = new_left;
    _cap = new_cap;
}

#endif  // LIB_MULTI_STACK_MULTI_STACK_H_