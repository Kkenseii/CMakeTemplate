// Copyright 2026 Fomin Egor

#ifndef LIB_LIST_LIST_H_
#define LIB_LIST_LIST_H_

#include <cstddef>
#include <stdexcept>


template <class T>
struct TNode {
    T data;
    TNode* next;

    explicit TNode(const T& value, TNode* next_node = nullptr)
        : data(value), next(next_node) {
    }
};


template <class T>
class List {
    TNode<T>* _head;
    TNode<T>* _tail;
    size_t _size;

public:
    template <class Type>
    class Iterator {
        Type* _cur;
        friend class List;

    public:
        explicit Iterator(Type* cur = nullptr) {
            _cur = cur;
        }

        Iterator& operator=(const Iterator& other) {
            _cur = other._cur;
            return *this;
        }

        bool operator==(const Iterator& other) const {
            return _cur == other._cur;
        }

        bool operator!=(const Iterator& other) const {
            return _cur != other._cur;
        }

        Iterator& operator++() {
            _cur = _cur->next;
            return *this;
        }

        Iterator operator++(int) {
            Iterator old = *this;
            _cur = _cur->next;
            return old;
        }

        Iterator& operator+=(int n) {
            for (int i = 0; i < n; ++i) {
                _cur = _cur->next;
            }
            return *this;
        }

        Iterator operator+(int n) const {
            Iterator result = *this;
            result += n;
            return result;
        }

        auto& operator*() const {
            return _cur->data;
        }

        auto* operator->() const {
            return &(_cur->data);
        }
    };

    typedef Iterator<TNode<T>> iterator;

    List();
    List(const List& other);
    ~List();
    List& operator=(const List& other);

    iterator begin() const noexcept;
    iterator end() const noexcept;

    bool empty() const;
    size_t size() const;

    T& front();
    T& back();

    void push_front(const T& value);
    void push_back(const T& value);
    void pop_front();
    void clear();

    iterator find(const T& value) const;
};

template <class T>
List<T>::List() {
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
}

template <class T>
List<T>::List(const List& other) {
    _head = nullptr;
    _tail = nullptr;
    _size = 0;
    for (iterator it = other.begin(); it != other.end(); ++it) {
        push_back(*it);
    }
}

template <class T>
List<T>::~List() {
    clear();
}

template <class T>
List<T>& List<T>::operator=(const List& other) {
    if (this != &other) {
        clear();
        for (iterator it = other.begin(); it != other.end(); ++it) {
            push_back(*it);
        }
    }
    return *this;
}

template <class T>
typename List<T>::iterator List<T>::begin() const noexcept {
    return iterator(_head);
}

template <class T>
typename List<T>::iterator List<T>::end() const noexcept {
    return iterator(nullptr);
}

template <class T>
bool List<T>::empty() const {
    return _size == 0;
}

template <class T>
size_t List<T>::size() const {
    return _size;
}

template <class T>
T& List<T>::front() {
    if (_head == nullptr) {
        throw std::out_of_range("empty list");
    }
    return _head->data;
}

template <class T>
T& List<T>::back() {
    if (_tail == nullptr) {
        throw std::out_of_range("empty list");
    }
    return _tail->data;
}

template <class T>
void List<T>::push_front(const T& value) {
    TNode<T>* node = new TNode<T>(value, _head);
    _head = node;
    if (_tail == nullptr) {
        _tail = node;
    }
    ++_size;
}

template <class T>
void List<T>::push_back(const T& value) {
    TNode<T>* node = new TNode<T>(value);
    if (_tail == nullptr) {
        _head = node;
    }
    else {
        _tail->next = node;
    }
    _tail = node;
    ++_size;
}

template <class T>
void List<T>::pop_front() {
    if (_head == nullptr) {
        throw std::out_of_range("empty list");
    }
    TNode<T>* old = _head;
    _head = _head->next;
    if (_head == nullptr) {
        _tail = nullptr;
    }
    delete old;
    --_size;
}

template <class T>
void List<T>::clear() {
    while (_head != nullptr) {
        pop_front();
    }
}

template <class T>
typename List<T>::iterator List<T>::find(const T& value) const {
    for (iterator it = begin(); it != end(); ++it) {
        if (*it == value) {
            return it;
        }
    }
    return end();
}

#endif  // LIB_LIST_LIST_H_