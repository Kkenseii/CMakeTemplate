// Copyright 2026 Fomin Egor

#ifndef LIB__
#define LIB__


template<typename T>
struct TNode {
	T _data;
	TNode* _prev;
	TNode* _next;
	explicit TNode(const T& value, TNode* _prev_node = nullptr, TNode* _next_node = nullptr) : _data(value), _prev(_prev_node), _next(_next_node) {}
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
		 Type* _cur; //TNode<T>* _cur 
		 friend class DoubleLinkedList;

	 public:
		explicit Iterator(Type* cur = nullptr) {
			_cur = cur;
		}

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

		Iterator& operator++(int) noexcept {
			Iterator temp = *this;
			_cur = _cur->_next;
			return temp;
		}

		Iterator& operator+=(int n) noexcept {
			fot(int i = 0; i < n; i++) {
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

		Iterator& operator--(int) noexcept {
			Iterator temp = *this;
			_cur = _cur->_prev;
			return temp;
		}

		Iterator& operator-=(int n) {
			for (int i = 0; i < n; ++i) {
				_cur = _cur->prev;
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

	Iterator begin() noexcept {
		return Iterator(_head);
	}

	Iterator end() noexcept {
		return Iterator(nullptr);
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
		return _head->data;
	}

	T& back() {
		if (_tail == nullptr) {
			throw std::out_of_range("empty list");
		}
		return _tail->data;
	}

	const T& back() const {
		if (_tail == nullptr) {
			throw std::out_of_range("empty list");
		}
		return _tail->data;
	}

	void push_back(const T& value) {
		TNode<T>* node = new TNode<T>(value, _tail, nullptr);
		if (_tail == nullptr) {
			_head = node;
		}
		else {
			_tail->next = node;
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
			_head->prev = node;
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
		TNode<T>* prev = next->prev;
		TNode<T>* node = new TNode<T>(value, prev, next);
		prev->next = node;
		next->prev = node;
		_size++;
		return iterator(node);
	}

	iterator erase(iterator pos) {
		if (pos._cur == nullptr) {
			throw std::invalid_argument("erase at end");
		}
		TNode<T>* node = pos._cur;
		TNode<T>* next = node->next;
		if (node->prev == nullptr) {
			_head = node->next;
		}
		else {
			node->prev->next = node->next;
		}
		if (node->next == nullptr) {
			_tail = node->prev;
		}
		else {
			node->next->prev = node->prev;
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

	DoubleLinkedList(const List& other) {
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

#endif  // LIB__