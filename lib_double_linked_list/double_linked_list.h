// Copyright 2026 Fomin Egor

#ifndef LIB_DOUBLE_LINKED_LIST_DOUBLE_LINKED_LIST_H_
#define LIB_DOUBLE_LINKED_LIST_DOUBLE_LINKED_LIST_H_

#include <cstddef>
#include <stdexcept>

template<typename T>
struct TNode {
    T _data;
    TNode* _prev;
    TNode* _next;
    explicit TNode(const T& value, TNode* prev_node = nullptr,
        TNode* next_node = nullptr)
        : _data(value), _prev(prev_node), _next(next_node) {
    }
};

template<typename T>
class DoubleLinkedList {
    TNode<T>* _head;
    TNode<T>* _tail;
    size_t _size;

public:
    template<class Type>
    class Iterator {
    private:
        Type* _cur;
        friend class DoubleLinkedList;

    public:
        explicit Iterator(Type* cur = nullptr) {
            _cur = cur;
        }

        Iterator(const Iterator& other) = default;

        Iterator& operator=(const Iterator& other) noexcept {
            if (this != &other) {
                _cur = other._cur;
            }
            return *this;
        }

        bool operator==(const Iterator& other) const noexcept {
            return _cur == other._cur;
        }
        bool operator!=(const Iterator& other) const noexcept {
            return _cur != other._cur;
        }

        Iterator& operator++() noexcept {
            _cur = _cur->_next;
            return *this;
        }

        Iterator operator++(int) noexcept {
            Iterator temp = *this;
            _cur = _cur->_next;
            return temp;
        }

        Iterator& operator+=(int n) noexcept {
            for (int i = 0; i < n; i++) {
                _cur = _cur->_next;
            }
            return *this;
        }

        Iterator operator+(int n) const {
            Iterator result = *this;
            result += n;
            return result;
        }

        Iterator& operator--() noexcept {
            _cur = _cur->_prev;
            return *this;
        }

        Iterator operator--(int) noexcept {
            Iterator temp = *this;
            _cur = _cur->_prev;
            return temp;
        }

        Iterator& operator-=(int n) {
            for (int i = 0; i < n; ++i) {
                _cur = _cur->_prev;
            }
            return *this;
        }

        Iterator operator-(int n) const {
            Iterator result = *this;
            result -= n;
            return result;
        }

        auto& operator*() const noexcept {
            return _cur->_data;
        }

        auto* operator->() const noexcept {
            return &(_cur->_data);
        }
    };

    typedef Iterator<TNode<T>> iterator;
    typedef Iterator<const TNode<T>> const_iterator;

    iterator begin() noexcept {
        return iterator(_head);
    }

    iterator end() noexcept {
        return iterator(nullptr);
    }

    const_iterator begin() const noexcept {
        return const_iterator(_head);
    }

    const_iterator end() const noexcept {
        return const_iterator(nullptr);
    }

    bool empty() const noexcept {
        return _size == 0;
    }

    size_t size() const noexcept {
        return _size;
    }

    T& front() {
        if (_head == nullptr) {
            throw std::out_of_range("List is empty");
        }
        return _head->_data;
    }

    const T& front() const {
        if (_head == nullptr) {
            throw std::out_of_range("empty list");
        }
        return _head->_data;
    }

    T& back() {
        if (_tail == nullptr) {
            throw std::out_of_range("empty list");
        }
        return _tail->_data;
    }

    const T& back() const {
        if (_tail == nullptr) {
            throw std::out_of_range("empty list");
        }
        return _tail->_data;
    }

    void push_back(const T& value) {
        TNode<T>* node = new TNode<T>(value, _tail, nullptr);
        if (_tail == nullptr) {
            _head = node;
        }
        else {
            _tail->_next = node;
        }
        _tail = node;
        _size++;
    }

    void push_front(const T& value) {
        TNode<T>* node = new TNode<T>(value, nullptr, _head);
        if (_head == nullptr) {
            _tail = node;
        }
        else {
            _head->_prev = node;
        }
        _head = node;
        _size++;
    }

    iterator insert(iterator pos, const T& value) {
        if (pos._cur == nullptr) {
            push_back(value);
            return iterator(_tail);
        }
        if (pos._cur == _head) {
            push_front(value);
            return iterator(_head);
        }
        TNode<T>* next = pos._cur;
        TNode<T>* prev = next->_prev;
        TNode<T>* node = new TNode<T>(value, prev, next);
        prev->_next = node;
        next->_prev = node;
        _size++;
        return iterator(node);
    }

    iterator erase(iterator pos) {
        if (pos._cur == nullptr) {
            throw std::invalid_argument("erase at end");
        }
        TNode<T>* node = pos._cur;
        TNode<T>* next = node->_next;
        if (node->_prev == nullptr) {
            _head = node->_next;
        }
        else {
            node->_prev->_next = node->_next;
        }
        if (node->_next == nullptr) {
            _tail = node->_prev;
        }
        else {
            node->_next->_prev = node->_prev;
        }
        delete node;
        _size--;
        return iterator(next);
    }

    void pop_front() {
        if (_head == nullptr) {
            throw std::out_of_range("empty list");
        }
        erase(iterator(_head));
    }

    void pop_back() {
        if (_tail == nullptr) {
            throw std::out_of_range("empty list");
        }
        erase(iterator(_tail));
    }

    void clear() {
        while (_head != nullptr) {
            pop_front();
        }
    }

    iterator find(const T& value) {
        for (iterator it = begin(); it != end(); ++it) {
            if (*it == value) {
                return it;
            }
        }
        return end();
    }

    const_iterator find(const T& value) const {
        for (const_iterator it = begin(); it != end(); it++) {
            if (*it == value) {
                return it;
            }
        }
        return end();
    }

    DoubleLinkedList() : _head(nullptr), _tail(nullptr), _size(0) {}

    DoubleLinkedList(const DoubleLinkedList& other) {
        _head = nullptr;
        _tail = nullptr;
        _size = 0;
        for (const_iterator it = other.begin(); it != other.end(); ++it) {
            push_back(*it);
        }
    }

    ~DoubleLinkedList() {
        clear();
    }

    DoubleLinkedList& operator=(const DoubleLinkedList& other) {
        if (this != &other) {
            clear();
            for (const_iterator it = other.begin(); it != other.end(); it++) {
                push_back(*it);
            }
        }
        return *this;
    }
};

#endif  // LIB_DOUBLE_LINKED_LIST_DOUBLE_LINKED_LIST_H_