// Copyright 2026 Fomin Egor

#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>
#include <string>

// #include "../lib_queue_on_mass/queue_on_mass.h"
#include "../lib_queue_on_list/queue_on_list.h"

TEST(QueueOnMassTest, NewQueueIsEmpty) {
    QueueOnMass<int> q(5);
    EXPECT_TRUE(q.is_empty());
    EXPECT_FALSE(q.is_full());
}

TEST(QueueOnMassTest, PushMakesQueueNotEmpty) {
    QueueOnMass<int> q(5);
    q.push(1);
    EXPECT_FALSE(q.is_empty());
}

TEST(QueueOnMassTest, QueueBecomesFull) {
    QueueOnMass<int> q(2);
    q.push(1);
    EXPECT_FALSE(q.is_full());
    q.push(2);
    EXPECT_TRUE(q.is_full());
}

TEST(QueueOnMassTest, PushToFullQueueThrows) {
    QueueOnMass<int> q(2);
    q.push(1);
    q.push(2);
    EXPECT_THROW(q.push(3), std::invalid_argument);
}

TEST(QueueOnMassTest, PopFromEmptyQueueThrows) {
    QueueOnMass<int> q(2);
    EXPECT_THROW(q.pop(), std::invalid_argument);
}

TEST(QueueOnMassTest, FrontOfEmptyQueueThrows) {
    QueueOnMass<int> q(2);
    EXPECT_THROW(q.front(), std::invalid_argument);
}

TEST(QueueOnMassTest, BackOfEmptyQueueThrows) {
    QueueOnMass<int> q(2);
    EXPECT_THROW(q.back(), std::invalid_argument);
}

TEST(QueueOnMassTest, PopFollowsFifoOrder) {
    QueueOnMass<int> q(5);
    for (int i = 1; i <= 5; i++) {
        q.push(i);
    }
    for (int i = 1; i <= 5; i++) {
        EXPECT_EQ(q.pop(), i);
    }
    EXPECT_TRUE(q.is_empty());
}

TEST(QueueOnMassTest, FrontAndBack) {
    QueueOnMass<int> q(5);
    q.push(1);
    q.push(2);
    q.push(3);
    EXPECT_EQ(q.front(), 1);
    EXPECT_EQ(q.back(), 3);
}

TEST(QueueOnMassTest, FrontAndBackDoNotRemove) {
    QueueOnMass<int> q(3);
    q.push(1);
    q.front();
    q.back();
    EXPECT_FALSE(q.is_empty());
    EXPECT_EQ(q.pop(), 1);
}

TEST(QueueOnMassTest, FrontReturnsModifiableReference) {
    QueueOnMass<int> q(3);
    q.push(1);
    q.push(2);
    q.front() = 10;
    q.back() = 20;
    EXPECT_EQ(q.pop(), 10);
    EXPECT_EQ(q.pop(), 20);
}

TEST(QueueOnMassTest, FrontAndBackEqualForSingleElement) {
    QueueOnMass<int> q(3);
    q.push(7);
    EXPECT_EQ(q.front(), 7);
    EXPECT_EQ(q.back(), 7);
}

TEST(QueueOnMassTest, PopFromFullQueueMakesItNotFull) {
    QueueOnMass<int> q(2);
    q.push(1);
    q.push(2);
    q.pop();
    EXPECT_FALSE(q.is_full());
}

TEST(QueueOnMassTest, WrapAroundKeepsOrder) {
    QueueOnMass<int> q(3);
    q.push(1);
    q.push(2);
    q.push(3);
    EXPECT_EQ(q.pop(), 1);
    EXPECT_EQ(q.pop(), 2);
    q.push(4);
    q.push(5);
    EXPECT_TRUE(q.is_full());
    EXPECT_EQ(q.front(), 3);
    EXPECT_EQ(q.back(), 5);
    EXPECT_EQ(q.pop(), 3);
    EXPECT_EQ(q.pop(), 4);
    EXPECT_EQ(q.pop(), 5);
    EXPECT_TRUE(q.is_empty());
}

TEST(QueueOnMassTest, ManyCyclesThroughBuffer) {
    QueueOnMass<int> q(3);
    for (int i = 0; i < 100; i++) {
        q.push(i);
        EXPECT_EQ(q.pop(), i);
    }
    EXPECT_TRUE(q.is_empty());
}

TEST(QueueOnMassTest, FullThrowsAfterWrapAround) {
    QueueOnMass<int> q(2);
    q.push(1);
    q.push(2);
    q.pop();
    q.push(3);
    EXPECT_THROW(q.push(4), std::invalid_argument);
}

TEST(QueueOnMassTest, QueueOfSizeOne) {
    QueueOnMass<int> q(1);
    q.push(5);
    EXPECT_TRUE(q.is_full());
    EXPECT_THROW(q.push(6), std::invalid_argument);
    EXPECT_EQ(q.pop(), 5);
    EXPECT_TRUE(q.is_empty());
    q.push(6);
    EXPECT_EQ(q.pop(), 6);
}

TEST(QueueOnMassTest, WorksWithStrings) {
    QueueOnMass<std::string> q(3);
    q.push("a");
    q.push("bb");
    EXPECT_EQ(q.front(), "a");
    EXPECT_EQ(q.pop(), "a");
    EXPECT_EQ(q.pop(), "bb");
}

TEST(QueueOnMassTest, CopyOfEmptyQueueIsEmpty) {
    QueueOnMass<int> q(3);
    QueueOnMass<int> copy(q);
    EXPECT_TRUE(copy.is_empty());
}

TEST(QueueOnMassTest, CopyHasSameContent) {
    QueueOnMass<int> q(5);
    q.push(1);
    q.push(2);
    q.push(3);
    QueueOnMass<int> copy(q);
    EXPECT_EQ(copy.pop(), 1);
    EXPECT_EQ(copy.pop(), 2);
    EXPECT_EQ(copy.pop(), 3);
    EXPECT_TRUE(copy.is_empty());
}

TEST(QueueOnMassTest, CopyAfterWrapAroundKeepsOrder) {
    QueueOnMass<int> q(3);
    q.push(1);
    q.push(2);
    q.push(3);
    q.pop();
    q.push(4);
    QueueOnMass<int> copy(q);
    EXPECT_EQ(copy.pop(), 2);
    EXPECT_EQ(copy.pop(), 3);
    EXPECT_EQ(copy.pop(), 4);
}

TEST(QueueOnMassTest, CopyOfFullQueueIsFull) {
    QueueOnMass<int> q(2);
    q.push(1);
    q.push(2);
    QueueOnMass<int> copy(q);
    EXPECT_TRUE(copy.is_full());
    EXPECT_THROW(copy.push(3), std::invalid_argument);
}

TEST(QueueOnMassTest, CopyIsIndependentFromOriginal) {
    QueueOnMass<int> q(5);
    q.push(1);
    q.push(2);
    QueueOnMass<int> copy(q);
    copy.pop();
    copy.push(99);
    q.front() = 50;
    EXPECT_EQ(q.front(), 50);
    EXPECT_EQ(copy.front(), 2);
    EXPECT_EQ(copy.back(), 99);
}
