// Copyright 2026 Fomin Egor

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "../lib_double_linked_list/double_linked_list.h"

namespace {

    struct Point {
        int x;
        int y;
        bool operator==(const Point& o) const { return x == o.x && y == o.y; }
    };


    DoubleLinkedList<int> make_list(int n) {
        DoubleLinkedList<int> l;
        for (int i = 1; i <= n; i++) {
            l.push_back(i);
        }
        return l;
    }

}

// ------------------------- Constructors, size ---------------------------

TEST(DoubleLinkedListTest, NewListIsEmpty) {
    DoubleLinkedList<int> l;
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(l.size(), 0u);
    EXPECT_TRUE(l.begin() == l.end());
}

TEST(DoubleLinkedListTest, CopyConstructorMakesDeepCopy) {
    DoubleLinkedList<int> a = make_list(3);
    DoubleLinkedList<int> b(a);
    EXPECT_EQ(b.size(), 3u);
    *b.begin() = 100;
    b.push_back(4);
    EXPECT_EQ(a.front(), 1);
    EXPECT_EQ(a.size(), 3u);
    EXPECT_EQ(b.front(), 100);
    EXPECT_EQ(b.back(), 4);
}

TEST(DoubleLinkedListTest, CopyOfEmptyListIsEmpty) {
    DoubleLinkedList<int> a;
    DoubleLinkedList<int> b(a);
    EXPECT_TRUE(b.empty());
    b.push_back(1);
    EXPECT_TRUE(a.empty());
}

TEST(DoubleLinkedListTest, AssignmentReplacesContent) {
    DoubleLinkedList<int> a = make_list(3);
    DoubleLinkedList<int> b;
    b.push_back(9);
    b.push_back(8);
    b.push_back(7);
    b.push_back(6);
    b = a;
    EXPECT_EQ(b.size(), 3u);
    EXPECT_EQ(b.front(), 1);
    EXPECT_EQ(b.back(), 3);
    b.pop_front();
    EXPECT_EQ(a.size(), 3u);
}

TEST(DoubleLinkedListTest, SelfAssignmentKeepsContent) {
    DoubleLinkedList<int> a = make_list(3);
    DoubleLinkedList<int>& ref = a;
    a = ref;
    EXPECT_EQ(a.size(), 3u);
    EXPECT_EQ(a.front(), 1);
    EXPECT_EQ(a.back(), 3);
}

TEST(DoubleLinkedListTest, AssignEmptyListClearsTarget) {
    DoubleLinkedList<int> a;
    DoubleLinkedList<int> b = make_list(3);
    b = a;
    EXPECT_TRUE(b.empty());
    EXPECT_TRUE(b.begin() == b.end());
}

// --------------------------- front / back ------------------------------

TEST(DoubleLinkedListTest, FrontAndBackAfterPushes) {
    DoubleLinkedList<int> l;
    l.push_back(2);
    l.push_front(1);
    l.push_back(3);
    EXPECT_EQ(l.size(), 3u);
    EXPECT_FALSE(l.empty());
    EXPECT_EQ(l.front(), 1);
    EXPECT_EQ(l.back(), 3);
}

TEST(DoubleLinkedListTest, FrontAndBackReturnReferences) {
    DoubleLinkedList<int> l = make_list(2);
    l.front() = 10;
    l.back() = 20;
    EXPECT_EQ(*l.begin(), 10);
    EXPECT_EQ(*(l.begin() + 1), 20);
}

TEST(DoubleLinkedListTest, ConstFrontAndBack) {
    const DoubleLinkedList<int> l = make_list(3);
    EXPECT_EQ(l.front(), 1);
    EXPECT_EQ(l.back(), 3);
    EXPECT_EQ(l.size(), 3u);
}

TEST(DoubleLinkedListTest, FrontAndBackOfEmptyListThrow) {
    DoubleLinkedList<int> l;
    EXPECT_THROW(l.front(), std::out_of_range);
    EXPECT_THROW(l.back(), std::out_of_range);
    const DoubleLinkedList<int> c;
    EXPECT_THROW(c.front(), std::out_of_range);
    EXPECT_THROW(c.back(), std::out_of_range);
}

TEST(DoubleLinkedListTest, SingleElementIsFrontAndBack) {
    DoubleLinkedList<int> l;
    l.push_front(5);
    EXPECT_EQ(l.front(), 5);
    EXPECT_EQ(l.back(), 5);
    EXPECT_TRUE(l.begin() + 1 == l.end());
}

// ----------------------------- push / pop ------------------------------

TEST(DoubleLinkedListTest, PushFrontKeepsBothDirectionsLinked) {
    DoubleLinkedList<int> l;
    for (int i = 3; i >= 1; i--) l.push_front(i);
    int expected = 1;
    for (auto it = l.begin(); it != l.end(); ++it) {
        EXPECT_EQ(*it, expected++);
    }
    auto it = l.begin() + 2;
    EXPECT_EQ(*it, 3);
    EXPECT_EQ(*(--it), 2);
    EXPECT_EQ(*(--it), 1);
}

TEST(DoubleLinkedListTest, PushBackKeepsBothDirectionsLinked) {
    DoubleLinkedList<int> l = make_list(3);
    auto it = l.begin() + 2;
    EXPECT_EQ(*it, 3);
    EXPECT_EQ(*(--it), 2);
    EXPECT_EQ(*(--it), 1);
}

TEST(DoubleLinkedListTest, PopFront) {
    DoubleLinkedList<int> l = make_list(3);
    l.pop_front();
    EXPECT_EQ(l.size(), 2u);
    EXPECT_EQ(l.front(), 2);
    EXPECT_EQ(l.back(), 3);
}

TEST(DoubleLinkedListTest, PopBack) {
    DoubleLinkedList<int> l = make_list(3);
    l.pop_back();
    EXPECT_EQ(l.size(), 2u);
    EXPECT_EQ(l.front(), 1);
    EXPECT_EQ(l.back(), 2);
}

TEST(DoubleLinkedListTest, PopLastElementEmptiesList) {
    DoubleLinkedList<int> l;
    l.push_back(1);
    l.pop_back();
    EXPECT_TRUE(l.empty());
    EXPECT_TRUE(l.begin() == l.end());
    l.push_front(2);
    l.pop_front();
    EXPECT_TRUE(l.empty());
    l.push_back(3);
    EXPECT_EQ(l.front(), 3);
    EXPECT_EQ(l.back(), 3);
}

TEST(DoubleLinkedListTest, PopFromEmptyListThrows) {
    DoubleLinkedList<int> l;
    EXPECT_THROW(l.pop_front(), std::out_of_range);
    EXPECT_THROW(l.pop_back(), std::out_of_range);
}

TEST(DoubleLinkedListTest, PopsFromBothEndsUntilEmpty) {
    DoubleLinkedList<int> l = make_list(4);
    l.pop_front();
    l.pop_back();
    EXPECT_EQ(l.front(), 2);
    EXPECT_EQ(l.back(), 3);
    l.pop_back();
    l.pop_front();
    EXPECT_TRUE(l.empty());
}

// ------------------------------- insert --------------------------------

TEST(DoubleLinkedListTest, InsertIntoEmptyListAtEnd) {
    DoubleLinkedList<int> l;
    auto it = l.insert(l.end(), 1);
    EXPECT_EQ(*it, 1);
    EXPECT_EQ(l.size(), 1u);
    EXPECT_EQ(l.front(), 1);
    EXPECT_EQ(l.back(), 1);
}

TEST(DoubleLinkedListTest, InsertAtBegin) {
    DoubleLinkedList<int> l;
    l.push_back(2);
    l.push_back(3);
    auto it = l.insert(l.begin(), 1);
    EXPECT_EQ(*it, 1);
    EXPECT_TRUE(it == l.begin());
    EXPECT_EQ(l.front(), 1);
    EXPECT_EQ(l.size(), 3u);
}

TEST(DoubleLinkedListTest, InsertInMiddleInsertsBeforePos) {
    DoubleLinkedList<int> l;
    l.push_back(1);
    l.push_back(3);
    auto it = l.insert(l.begin() + 1, 2);
    EXPECT_EQ(*it, 2);
    EXPECT_EQ(l.size(), 3u);
    int expected = 1;
    for (auto x = l.begin(); x != l.end(); ++x) {
        EXPECT_EQ(*x, expected++);
    }
    EXPECT_EQ(*(--it), 1);
}

TEST(DoubleLinkedListTest, InsertAtEnd) {
    DoubleLinkedList<int> l = make_list(2);
    auto it = l.insert(l.end(), 3);
    EXPECT_EQ(*it, 3);
    EXPECT_EQ(l.back(), 3);
    EXPECT_EQ(*(--it), 2);
}

// ------------------------------- erase ---------------------------------

TEST(DoubleLinkedListTest, EraseHeadReturnsNext) {
    DoubleLinkedList<int> l = make_list(3);
    auto it = l.erase(l.begin());
    EXPECT_EQ(*it, 2);
    EXPECT_EQ(l.front(), 2);
    EXPECT_EQ(l.size(), 2u);
}

TEST(DoubleLinkedListTest, EraseMiddleReturnsNext) {
    DoubleLinkedList<int> l = make_list(3);
    auto it = l.erase(l.begin() + 1);
    EXPECT_EQ(*it, 3);
    EXPECT_EQ(l.size(), 2u);
    EXPECT_EQ(l.front(), 1);
    EXPECT_EQ(l.back(), 3);
    EXPECT_EQ(*(--it), 1);
}

TEST(DoubleLinkedListTest, EraseTailReturnsEnd) {
    DoubleLinkedList<int> l = make_list(3);
    auto it = l.erase(l.begin() + 2);
    EXPECT_TRUE(it == l.end());
    EXPECT_EQ(l.back(), 2);
    EXPECT_EQ(l.size(), 2u);
}

TEST(DoubleLinkedListTest, EraseOnlyElement) {
    DoubleLinkedList<int> l;
    l.push_back(1);
    auto it = l.erase(l.begin());
    EXPECT_TRUE(it == l.end());
    EXPECT_TRUE(l.empty());
}

TEST(DoubleLinkedListTest, EraseEndThrows) {
    DoubleLinkedList<int> l = make_list(2);
    EXPECT_THROW(l.erase(l.end()), std::invalid_argument);
    EXPECT_EQ(l.size(), 2u);
}

TEST(DoubleLinkedListTest, EraseEveryElementInLoop) {
    DoubleLinkedList<int> l = make_list(5);
    auto it = l.begin();
    while (it != l.end()) {
        it = l.erase(it);
    }
    EXPECT_TRUE(l.empty());
}

// --------------------------- clear / find ------------------------------

TEST(DoubleLinkedListTest, ClearEmptiesList) {
    DoubleLinkedList<int> l = make_list(5);
    l.clear();
    EXPECT_TRUE(l.empty());
    EXPECT_EQ(l.size(), 0u);
    EXPECT_TRUE(l.begin() == l.end());
    l.push_back(1);
    EXPECT_EQ(l.front(), 1);
}

TEST(DoubleLinkedListTest, ClearOfEmptyListIsSafe) {
    DoubleLinkedList<int> l;
    l.clear();
    EXPECT_TRUE(l.empty());
}

TEST(DoubleLinkedListTest, FindExistingElement) {
    DoubleLinkedList<int> l = make_list(5);
    auto it = l.find(4);
    EXPECT_EQ(*it, 4);
    EXPECT_TRUE(it == l.begin() + 3);
    *it = 40;
    EXPECT_EQ(*(l.begin() + 3), 40);
}

TEST(DoubleLinkedListTest, FindReturnsFirstOccurrence) {
    DoubleLinkedList<int> l;
    l.push_back(7);
    l.push_back(1);
    l.push_back(7);
    EXPECT_TRUE(l.find(7) == l.begin());
}

TEST(DoubleLinkedListTest, FindMissingElementReturnsEnd) {
    DoubleLinkedList<int> l = make_list(3);
    EXPECT_TRUE(l.find(99) == l.end());
    DoubleLinkedList<int> empty;
    EXPECT_TRUE(empty.find(1) == empty.end());
}

TEST(DoubleLinkedListTest, ConstFind) {
    const DoubleLinkedList<int> l = make_list(3);
    auto it = l.find(2);
    EXPECT_EQ(*it, 2);
    EXPECT_TRUE(l.find(99) == l.end());
}

// ------------------------------ Iterator -------------------------------

TEST(DoubleLinkedListIteratorTest, DereferenceAllowsModification) {
    DoubleLinkedList<int> l = make_list(2);
    *l.begin() = 10;
    *(l.begin() + 1) += 5;
    EXPECT_EQ(l.front(), 10);
    EXPECT_EQ(l.back(), 7);
}

TEST(DoubleLinkedListIteratorTest, ArrowOperator) {
    DoubleLinkedList<Point> l;
    l.push_back({ 1, 2 });
    auto it = l.begin();
    EXPECT_EQ(it->x, 1);
    it->y = 20;
    EXPECT_EQ(l.front().y, 20);
}

TEST(DoubleLinkedListIteratorTest, PrefixIncrement) {
    DoubleLinkedList<int> l = make_list(3);
    auto it = l.begin();
    EXPECT_EQ(*(++it), 2);
    EXPECT_EQ(*it, 2);
    ++it;
    ++it;
    EXPECT_TRUE(it == l.end());
}

TEST(DoubleLinkedListIteratorTest, PostfixIncrementReturnsOldValue) {
    DoubleLinkedList<int> l = make_list(3);
    auto it = l.begin();
    auto old = it++;
    EXPECT_EQ(*old, 1);
    EXPECT_EQ(*it, 2);
}

TEST(DoubleLinkedListIteratorTest, PrefixDecrement) {
    DoubleLinkedList<int> l = make_list(3);
    auto it = l.begin() + 2;
    EXPECT_EQ(*(--it), 2);
    EXPECT_EQ(*it, 2);
    --it;
    EXPECT_TRUE(it == l.begin());
}

TEST(DoubleLinkedListIteratorTest, PostfixDecrementReturnsOldValue) {
    DoubleLinkedList<int> l = make_list(3);
    auto it = l.begin() + 2;
    auto old = it--;
    EXPECT_EQ(*old, 3);
    EXPECT_EQ(*it, 2);
}

TEST(DoubleLinkedListIteratorTest, PlusAndPlusEquals) {
    DoubleLinkedList<int> l = make_list(5);
    auto it = l.begin();
    EXPECT_EQ(*(it + 3), 4);
    EXPECT_EQ(*it, 1);
    it += 4;
    EXPECT_EQ(*it, 5);
    it += 0;
    EXPECT_EQ(*it, 5);
    EXPECT_TRUE(l.begin() + 5 == l.end());
}

TEST(DoubleLinkedListIteratorTest, MinusAndMinusEquals) {
    DoubleLinkedList<int> l = make_list(5);
    auto it = l.begin() + 4;
    EXPECT_EQ(*(it - 2), 3);
    EXPECT_EQ(*it, 5);
    it -= 4;
    EXPECT_TRUE(it == l.begin());
    it -= 0;
    EXPECT_TRUE(it == l.begin());
}

TEST(DoubleLinkedListIteratorTest, CompareAndAssign) {
    DoubleLinkedList<int> l = make_list(2);
    auto a = l.begin();
    auto b = l.end();
    b = a;
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    ++b;
    EXPECT_TRUE(a != b);
    EXPECT_FALSE(a == b);
    b = b;
    EXPECT_EQ(*b, 2);
}

TEST(DoubleLinkedListIteratorTest, DefaultIteratorEqualsEnd) {
    DoubleLinkedList<int> l;
    DoubleLinkedList<int>::iterator it;
    EXPECT_TRUE(it == l.end());
}

TEST(DoubleLinkedListIteratorTest, BackwardTraversalFromLastElement) {
    DoubleLinkedList<int> l = make_list(4);
    auto it = l.begin() + 3;
    int expected = 4;
    while (true) {
        EXPECT_EQ(*it, expected--);
        if (it == l.begin()) break;
        --it;
    }
    EXPECT_EQ(expected, 0);
}

TEST(DoubleLinkedListIteratorTest, RangeBasedFor) {
    DoubleLinkedList<int> l = make_list(4);
    for (auto& x : l) x *= 2;
    int sum = 0;
    for (int x : l) sum += x;
    EXPECT_EQ(sum, 20);
}

TEST(DoubleLinkedListIteratorTest, ConstIteratorTraversal) {
    const DoubleLinkedList<int> l = make_list(3);
    int sum = 0;
    for (DoubleLinkedList<int>::const_iterator it = l.begin(); it != l.end();
        ++it) {
        sum += *it;
    }
    EXPECT_EQ(sum, 6);
    auto it = l.begin() + 2;
    EXPECT_EQ(*it, 3);
    EXPECT_EQ(*(it - 1), 2);
    EXPECT_EQ(*(--it), 2);
    auto old = it++;
    EXPECT_EQ(*old, 2);
}

TEST(DoubleLinkedListIteratorTest, ConstIteratorArrow) {
    DoubleLinkedList<Point> src;
    src.push_back({ 3, 4 });
    const DoubleLinkedList<Point>& l = src;
    EXPECT_EQ(l.begin()->x, 3);
    EXPECT_EQ(l.begin()->y, 4);
}

// --------------------------- Other types T -----------------------------

TEST(DoubleLinkedListTest, WorksWithStrings) {
    DoubleLinkedList<std::string> l;
    l.push_back("b");
    l.push_front("a");
    l.push_back("c");
    std::string joined;
    for (const auto& s : l) joined += s;
    EXPECT_EQ(joined, "abc");
    EXPECT_EQ(*l.find("b"), "b");
    l.erase(l.find("b"));
    EXPECT_EQ(l.size(), 2u);
}

TEST(DoubleLinkedListTest, ManyElements) {
    DoubleLinkedList<int> l;
    for (int i = 0; i < 10000; i++) l.push_back(i);
    EXPECT_EQ(l.size(), 10000u);
    EXPECT_EQ(l.back(), 9999);
    EXPECT_EQ(*(l.begin() + 5000), 5000);
    for (int i = 0; i < 5000; i++) l.pop_front();
    EXPECT_EQ(l.front(), 5000);
    l.clear();
    EXPECT_TRUE(l.empty());
}