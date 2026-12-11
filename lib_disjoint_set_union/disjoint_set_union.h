// Copyright 2026 Fomin Egor

#ifndef LIB_DISJOINT_SET_UNION_DISJOINT_SET_UNION_H_
#define LIB_DISJOINT_SET_UNION_DISJOINT_SET_UNION_H_

#include <cstddef>
#include <stdexcept>


class DSU {
private:
    size_t* _parent;
    size_t _size;
    size_t* _rank;

    size_t find_root(size_t index);

public:
    explicit DSU(size_t size);
    DSU(const DSU& other);
    DSU& operator=(const DSU& other);
    ~DSU();

    void unite(size_t a, size_t b);
    size_t find(size_t num);
};

DSU::DSU(size_t size) : _parent(new size_t[size]), _size(size),
_rank(new size_t[size]) {
    for (size_t i = 0; i < _size; i++) {
        _parent[i] = i;
        _rank[i] = 0;
    }
}

DSU::DSU(const DSU& other) : _parent(new size_t[other._size]),
_size(other._size),
_rank(new size_t[other._size]) {
    for (size_t i = 0; i < _size; i++) {
        _parent[i] = other._parent[i];
        _rank[i] = other._rank[i];
    }
}

DSU& DSU::operator=(const DSU& other) {
    if (this != &other) {
        DSU tmp(other);
        size_t* parent = _parent;
        size_t* rank = _rank;
        _parent = tmp._parent;
        _rank = tmp._rank;
        _size = tmp._size;
        tmp._parent = parent;
        tmp._rank = rank;
    }
    return *this;
}

DSU::~DSU() {
    delete[] _parent;
    delete[] _rank;
}

size_t DSU::find_root(size_t index) {
    if (_parent[index] == index) {
        return index;
    }
    _parent[index] = find_root(_parent[index]);
    return _parent[index];
}

size_t DSU::find(size_t num) {
    if (num < 1 || num > _size) {
        throw std::out_of_range("Your num is out of range");
    }
    return find_root(num - 1) + 1;
}

void DSU::unite(size_t a, size_t b) {
    size_t root_a = find(a) - 1;
    size_t root_b = find(b) - 1;
    if (root_a == root_b) {
        return;
    }

    if (_rank[root_a] < _rank[root_b]) {
        _parent[root_a] = root_b;
    }
    else {
        _parent[root_b] = root_a;
        if (_rank[root_a] == _rank[root_b]) {
            _rank[root_a]++;
        }
    }
}

#endif  // LIB_DISJOINT_SET_UNION_DISJOINT_SET_UNION_H__