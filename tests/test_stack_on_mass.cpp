// Copyright 2026 Fomin Egor

#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <string>

// #include "../lib_stack_on_mass/stack_on_mass.h"
#include "../lib_stack_on_list/stack_on_list.h"

TEST(StackOnMassTest, NewStackIsEmpty) {
    StackOnMass<int> s(5);
    EXPECT_TRUE(s.is_empty());
    EXPECT_FALSE(s.is_full());
}

TEST(StackOnMassTest, PushMakesStackNotEmpty) {
    StackOnMass<int> s(5);
    s.push(1);
    EXPECT_FALSE(s.is_empty());
}

TEST(StackOnMassTest, StackBecomesFull) {
    StackOnMass<int> s(3);
    s.push(1);
    s.push(2);
    EXPECT_FALSE(s.is_full());
    s.push(3);
    EXPECT_TRUE(s.is_full());
}

TEST(StackOnMassTest, PushToFullStackThrows) {
    StackOnMass<int> s(2);
    s.push(1);
    s.push(2);
    EXPECT_THROW(s.push(3), std::invalid_argument);
}

TEST(StackOnMassTest, PopFromEmptyStackThrows) {
    StackOnMass<int> s(2);
    EXPECT_THROW(s.pop(), std::invalid_argument);
}

TEST(StackOnMassTest, TopOfEmptyStackThrows) {
    StackOnMass<int> s(2);
    EXPECT_THROW(s.top(), std::invalid_argument);
}

TEST(StackOnMassTest, PopReturnsLastPushed) {
    StackOnMass<int> s(5);
    s.push(10);
    s.push(20);
    EXPECT_EQ(s.pop(), 20);
}

TEST(StackOnMassTest, PopFollowsLifoOrder) {
    StackOnMass<int> s(5);
    for (int i = 1; i <= 5; i++) {
        s.push(i);
    }
    for (int i = 5; i >= 1; i--) {
        EXPECT_EQ(s.pop(), i);
    }
    EXPECT_TRUE(s.is_empty());
}

TEST(StackOnMassTest, PopOnLastElementMakesStackEmpty) {
    StackOnMass<int> s(3);
    s.push(1);
    s.pop();
    EXPECT_TRUE(s.is_empty());
    EXPECT_THROW(s.pop(), std::invalid_argument);
}

TEST(StackOnMassTest, PopFromFullStackMakesItNotFull) {
    StackOnMass<int> s(2);
    s.push(1);
    s.push(2);
    s.pop();
    EXPECT_FALSE(s.is_full());
}

TEST(StackOnMassTest, TopReturnsLastPushed) {
    StackOnMass<int> s(5);
    s.push(7);
    s.push(8);
    EXPECT_EQ(s.top(), 8);
}

TEST(StackOnMassTest, TopDoesNotRemoveElement) {
    StackOnMass<int> s(5);
    s.push(7);
    s.top();
    s.top();
    EXPECT_FALSE(s.is_empty());
    EXPECT_EQ(s.top(), 7);
}

TEST(StackOnMassTest, TopReturnsModifiableReference) {
    StackOnMass<int> s(5);
    s.push(1);
    s.top() = 42;
    EXPECT_EQ(s.top(), 42);
    EXPECT_EQ(s.pop(), 42);
}

TEST(StackOnMassTest, PushAfterPopWorks) {
    StackOnMass<int> s(2);
    s.push(1);
    s.push(2);
    s.pop();
    s.push(3);
    EXPECT_EQ(s.pop(), 3);
    EXPECT_EQ(s.pop(), 1);
}

TEST(StackOnMassTest, FillAndEmptyRepeatedly) {
    StackOnMass<int> s(3);
    for (int round = 0; round < 3; round++) {
        s.push(1);
        s.push(2);
        s.push(3);
        EXPECT_TRUE(s.is_full());
        s.pop();
        s.pop();
        s.pop();
        EXPECT_TRUE(s.is_empty());
    }
}

TEST(StackOnMassTest, StackOfSizeOne) {
    StackOnMass<int> s(1);
    EXPECT_TRUE(s.is_empty());
    s.push(5);
    EXPECT_TRUE(s.is_full());
    EXPECT_THROW(s.push(6), std::invalid_argument);
    EXPECT_EQ(s.pop(), 5);
    EXPECT_TRUE(s.is_empty());
}

TEST(StackOnMassTest, WorksWithStrings) {
    StackOnMass<std::string> s(3);
    s.push("a");
    s.push("bb");
    EXPECT_EQ(s.top(), "bb");
    EXPECT_EQ(s.pop(), "bb");
    EXPECT_EQ(s.pop(), "a");
}

TEST(StackOnMassTest, WorksWithDouble) {
    StackOnMass<double> s(2);
    s.push(1.5);
    EXPECT_DOUBLE_EQ(s.top(), 1.5);
}

TEST(StackOnMassTest, CopyOfEmptyStackIsEmpty) {
    StackOnMass<int> s(3);
    StackOnMass<int> copy(s);
    EXPECT_TRUE(copy.is_empty());
    EXPECT_FALSE(copy.is_full());
}

TEST(StackOnMassTest, CopyHasSameContent) {
    StackOnMass<int> s(5);
    s.push(1);
    s.push(2);
    s.push(3);
    StackOnMass<int> copy(s);
    EXPECT_EQ(copy.pop(), 3);
    EXPECT_EQ(copy.pop(), 2);
    EXPECT_EQ(copy.pop(), 1);
    EXPECT_TRUE(copy.is_empty());
}

TEST(StackOnMassTest, CopyOfFullStackIsFull) {
    StackOnMass<int> s(2);
    s.push(1);
    s.push(2);
    StackOnMass<int> copy(s);
    EXPECT_TRUE(copy.is_full());
    EXPECT_THROW(copy.push(3), std::invalid_argument);
}

TEST(StackOnMassTest, CopyIsIndependentFromOriginal) {
    StackOnMass<int> s(5);
    s.push(1);
    s.push(2);
    StackOnMass<int> copy(s);
    copy.pop();
    copy.push(99);
    s.top() = 50;
    EXPECT_EQ(s.top(), 50);
    EXPECT_EQ(copy.top(), 99);
    s.pop();
    EXPECT_EQ(s.top(), 1);
    EXPECT_EQ(copy.pop(), 99);
    EXPECT_EQ(copy.pop(), 1);
}

TEST(StackOnMassTest, CopyKeepsCapacity) {
    StackOnMass<int> s(3);
    s.push(1);
    StackOnMass<int> copy(s);
    copy.push(2);
    copy.push(3);
    EXPECT_TRUE(copy.is_full());
}
