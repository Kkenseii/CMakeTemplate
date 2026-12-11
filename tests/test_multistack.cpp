// Copyright 2026 Fomin Egor

#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "../lib_multistack/multistack.h"

TEST(MultiStackTest, ZeroStacksThrows) {
    EXPECT_THROW(MultiStack<int>(0, 10), std::invalid_argument);
}

TEST(MultiStackTest, NewMultiStackIsEmpty) {
    MultiStack<int> ms(3, 14);
    EXPECT_EQ(ms.stacks_count(), 3u);
    EXPECT_EQ(ms.size(), 14u);
    EXPECT_FALSE(ms.is_full());
    for (size_t i = 0; i < 3; i++) {
        EXPECT_TRUE(ms.is_empty(i));
        EXPECT_EQ(ms.count(i), 0u);
    }
}

TEST(MultiStackTest, WrongIndexThrows) {
    MultiStack<int> ms(3, 10);
    EXPECT_THROW(ms.push(3, 1), std::out_of_range);
    EXPECT_THROW(ms.pop(3), std::out_of_range);
    EXPECT_THROW(ms.top(3), std::out_of_range);
    EXPECT_THROW(ms.is_empty(3), std::out_of_range);
    EXPECT_THROW(ms.count(3), std::out_of_range);
}

TEST(MultiStackTest, PopFromEmptyStackThrows) {
    MultiStack<int> ms(2, 10);
    EXPECT_THROW(ms.pop(0), std::invalid_argument);
}

TEST(MultiStackTest, TopOfEmptyStackThrows) {
    MultiStack<int> ms(2, 10);
    EXPECT_THROW(ms.top(1), std::invalid_argument);
}

TEST(MultiStackTest, PushMakesStackNotEmpty) {
    MultiStack<int> ms(2, 10);
    ms.push(1, 5);
    EXPECT_FALSE(ms.is_empty(1));
    EXPECT_TRUE(ms.is_empty(0));
    EXPECT_EQ(ms.count(1), 1u);
}

TEST(MultiStackTest, TopReturnsLastPushed) {
    MultiStack<int> ms(2, 10);
    ms.push(0, 1);
    ms.push(0, 2);
    EXPECT_EQ(ms.top(0), 2);
    EXPECT_EQ(ms.count(0), 2u);
}

TEST(MultiStackTest, TopReturnsModifiableReference) {
    MultiStack<int> ms(2, 10);
    ms.push(0, 1);
    ms.top(0) = 42;
    EXPECT_EQ(ms.pop(0), 42);
}

TEST(MultiStackTest, PopFollowsLifoOrder) {
    MultiStack<int> ms(2, 10);
    for (int i = 1; i <= 4; i++) {
        ms.push(0, i);
    }
    for (int i = 4; i >= 1; i--) {
        EXPECT_EQ(ms.pop(0), i);
    }
    EXPECT_TRUE(ms.is_empty(0));
}

TEST(MultiStackTest, StacksAreIndependent) {
    MultiStack<int> ms(3, 12);
    ms.push(0, 1);
    ms.push(1, 10);
    ms.push(2, 100);
    ms.push(1, 20);
    EXPECT_EQ(ms.pop(1), 20);
    EXPECT_EQ(ms.pop(0), 1);
    EXPECT_EQ(ms.pop(2), 100);
    EXPECT_EQ(ms.pop(1), 10);
}

TEST(MultiStackTest, FillOwnPartWithoutRepack) {
    // 14 cells, 3 stacks: parts of 5, 5 and 4 cells
    MultiStack<int> ms(3, 14);
    for (int i = 0; i < 4; i++) {
        ms.push(2, i);
    }
    EXPECT_EQ(ms.count(2), 4u);
    EXPECT_FALSE(ms.is_full());
}

TEST(MultiStackTest, ScenarioFromTask) {
    MultiStack<int> ms(3, 14);
    ms.push(0, 3);
    ms.push(0, 7);
    ms.push(2, 4);
    ms.push(2, 9);
    ms.push(2, 8);
    ms.push(2, 4);
    ms.pop(0);
    ms.push(0, 4);
    ms.push(2, 5);  // the third stack ran out of space: repack

    EXPECT_EQ(ms.count(0), 2u);
    EXPECT_EQ(ms.count(1), 0u);
    EXPECT_EQ(ms.count(2), 5u);

    EXPECT_EQ(ms.pop(2), 5);
    EXPECT_EQ(ms.pop(2), 4);
    EXPECT_EQ(ms.pop(2), 8);
    EXPECT_EQ(ms.pop(2), 9);
    EXPECT_EQ(ms.pop(2), 4);
    EXPECT_EQ(ms.pop(0), 4);
    EXPECT_EQ(ms.pop(0), 3);
}

TEST(MultiStackTest, RepackKeepsAllElements) {
    MultiStack<int> ms(3, 9);
    // each stack is filled up to its boundary (3 cells each)
    for (int i = 0; i < 3; i++) {
        ms.push(0, i);
        ms.push(1, 10 + i);
        ms.push(2, 20 + i);
    }
    ms.pop(1);
    ms.pop(1);
    // stack 0 has no space, but stack 1 has free cells
    ms.push(0, 3);
    ms.push(0, 4);
    EXPECT_EQ(ms.count(0), 5u);
    EXPECT_EQ(ms.pop(0), 4);
    EXPECT_EQ(ms.pop(0), 3);
    EXPECT_EQ(ms.pop(0), 2);
    EXPECT_EQ(ms.pop(0), 1);
    EXPECT_EQ(ms.pop(0), 0);
    EXPECT_EQ(ms.pop(1), 10);
    EXPECT_EQ(ms.pop(2), 22);
    EXPECT_EQ(ms.pop(2), 21);
    EXPECT_EQ(ms.pop(2), 20);
}

TEST(MultiStackTest, RepackMovesStacksInBothDirections) {
    MultiStack<int> ms(3, 12);
    // [0..3], [4..7], [8..11]
    for (int i = 0; i < 4; i++) {
        ms.push(0, i);
    }
    ms.push(1, 100);
    for (int i = 0; i < 4; i++) {
        ms.push(2, 200 + i);
    }
    // stack 0 overflows: stack 1 is almost empty, boundaries shift
    ms.push(0, 4);
    ms.push(0, 5);
    for (int i = 5; i >= 0; i--) {
        EXPECT_EQ(ms.pop(0), i);
    }
    EXPECT_EQ(ms.pop(1), 100);
    for (int i = 3; i >= 0; i--) {
        EXPECT_EQ(ms.pop(2), 200 + i);
    }
}

TEST(MultiStackTest, OneStackCanTakeAllMemory) {
    MultiStack<int> ms(3, 10);
    for (int i = 0; i < 10; i++) {
        ms.push(1, i);
    }
    EXPECT_TRUE(ms.is_full());
    EXPECT_EQ(ms.count(1), 10u);
    EXPECT_THROW(ms.push(1, 10), std::invalid_argument);
    for (int i = 9; i >= 0; i--) {
        EXPECT_EQ(ms.pop(1), i);
    }
}

TEST(MultiStackTest, PushToFullMultiStackThrowsForAnyStack) {
    MultiStack<int> ms(3, 6);
    for (int i = 0; i < 6; i++) {
        ms.push(static_cast<size_t>(i) % 3, i);
    }
    EXPECT_TRUE(ms.is_full());
    EXPECT_THROW(ms.push(0, 1), std::invalid_argument);
    EXPECT_THROW(ms.push(1, 1), std::invalid_argument);
    EXPECT_THROW(ms.push(2, 1), std::invalid_argument);
}

TEST(MultiStackTest, FullStackIsNotFullMultiStack) {
    MultiStack<int> ms(2, 10);
    for (int i = 0; i < 5; i++) {
        ms.push(0, i);
    }
    EXPECT_FALSE(ms.is_full());
}

TEST(MultiStackTest, PopFromFullMakesItNotFull) {
    MultiStack<int> ms(2, 4);
    ms.push(0, 1);
    ms.push(0, 2);
    ms.push(1, 3);
    ms.push(1, 4);
    EXPECT_TRUE(ms.is_full());
    ms.pop(0);
    EXPECT_FALSE(ms.is_full());
}

TEST(MultiStackTest, PushToAnotherStackAfterFullAndPop) {
    MultiStack<int> ms(2, 4);
    ms.push(0, 1);
    ms.push(0, 2);
    ms.push(1, 3);
    ms.push(1, 4);
    ms.pop(1);
    ms.push(0, 5);  // stack 0 needs a cell of stack 1
    EXPECT_EQ(ms.pop(0), 5);
    EXPECT_EQ(ms.pop(0), 2);
    EXPECT_EQ(ms.pop(0), 1);
    EXPECT_EQ(ms.pop(1), 3);
}

TEST(MultiStackTest, SingleStack) {
    MultiStack<int> ms(1, 3);
    ms.push(0, 1);
    ms.push(0, 2);
    ms.push(0, 3);
    EXPECT_TRUE(ms.is_full());
    EXPECT_THROW(ms.push(0, 4), std::invalid_argument);
    EXPECT_EQ(ms.pop(0), 3);
}

TEST(MultiStackTest, MemorySmallerThanStacksCount) {
    MultiStack<int> ms(3, 2);
    ms.push(2, 1);  // this stack initially has 0 cells
    ms.push(1, 2);
    EXPECT_TRUE(ms.is_full());
    EXPECT_THROW(ms.push(0, 3), std::invalid_argument);
    EXPECT_EQ(ms.pop(2), 1);
    EXPECT_EQ(ms.pop(1), 2);
}

TEST(MultiStackTest, ZeroMemoryAlwaysFull) {
    MultiStack<int> ms(2, 0);
    EXPECT_TRUE(ms.is_full());
    EXPECT_THROW(ms.push(0, 1), std::invalid_argument);
}

TEST(MultiStackTest, PushToStackWithZeroCapacityAfterRepack) {
    MultiStack<int> ms(3, 6);
    for (int i = 0; i < 6; i++) {
        ms.push(0, i);  // stack 0 takes all memory, the others have 0 cells
    }
    for (int i = 0; i < 3; i++) {
        ms.pop(0);
    }
    ms.push(2, 100);
    ms.push(1, 200);
    EXPECT_EQ(ms.pop(1), 200);
    EXPECT_EQ(ms.pop(2), 100);
    EXPECT_EQ(ms.pop(0), 2);
    EXPECT_EQ(ms.pop(0), 1);
    EXPECT_EQ(ms.pop(0), 0);
}

TEST(MultiStackTest, RepackWhenAllOtherStacksAreEmpty) {
    MultiStack<int> ms(3, 6);
    for (int i = 0; i < 6; i++) {
        ms.push(0, i);
    }
    for (int i = 0; i < 6; i++) {
        ms.pop(0);
    }
    // all stacks are empty, but stack 1 has no cells
    ms.push(1, 7);
    EXPECT_EQ(ms.top(1), 7);
}

TEST(MultiStackTest, WorksWithStrings) {
    MultiStack<std::string> ms(2, 4);
    ms.push(0, "a");
    ms.push(0, "bb");
    ms.push(0, "ccc");
    ms.push(1, "x");
    EXPECT_EQ(ms.pop(0), "ccc");
    EXPECT_EQ(ms.top(0), "bb");
    EXPECT_EQ(ms.pop(1), "x");
}

TEST(MultiStackTest, CopyHasSameContent) {
    MultiStack<int> ms(3, 12);
    ms.push(0, 1);
    ms.push(1, 2);
    ms.push(1, 3);
    ms.push(2, 4);
    MultiStack<int> copy(ms);
    EXPECT_EQ(copy.stacks_count(), 3u);
    EXPECT_EQ(copy.size(), 12u);
    EXPECT_EQ(copy.pop(0), 1);
    EXPECT_EQ(copy.pop(1), 3);
    EXPECT_EQ(copy.pop(1), 2);
    EXPECT_EQ(copy.pop(2), 4);
}

TEST(MultiStackTest, CopyIsIndependentFromOriginal) {
    MultiStack<int> ms(2, 6);
    ms.push(0, 1);
    ms.push(1, 2);
    MultiStack<int> copy(ms);
    copy.push(0, 10);
    copy.top(1) = 20;
    EXPECT_EQ(ms.count(0), 1u);
    EXPECT_EQ(ms.top(1), 2);
    EXPECT_EQ(copy.top(0), 10);
    EXPECT_EQ(copy.top(1), 20);
}

TEST(MultiStackTest, CopyCanRepackIndependently) {
    MultiStack<int> ms(2, 4);
    ms.push(0, 1);
    ms.push(0, 2);
    MultiStack<int> copy(ms);
    copy.push(0, 3);  // repack in the copy
    copy.push(0, 4);
    EXPECT_EQ(copy.count(0), 4u);
    EXPECT_EQ(ms.count(0), 2u);
    EXPECT_FALSE(ms.is_full());
}

TEST(MultiStackTest, AssignmentCopiesContent) {
    MultiStack<int> ms(2, 6);
    ms.push(0, 1);
    ms.push(1, 2);
    MultiStack<int> other(3, 9);
    other.push(2, 5);
    other = ms;
    EXPECT_EQ(other.stacks_count(), 2u);
    EXPECT_EQ(other.size(), 6u);
    EXPECT_EQ(other.pop(0), 1);
    EXPECT_EQ(other.pop(1), 2);
    EXPECT_EQ(ms.count(0), 1u);
}

TEST(MultiStackTest, SelfAssignmentKeepsContent) {
    MultiStack<int> ms(2, 6);
    ms.push(0, 1);
    MultiStack<int>& ref = ms;
    ms = ref;
    EXPECT_EQ(ms.pop(0), 1);
}

TEST(MultiStackTest, RandomOperationsMatchModel) {
    const size_t kStacks = 4;
    const size_t kSize = 20;
    std::mt19937 gen(12345);
    MultiStack<int> ms(kStacks, kSize);
    std::vector<std::vector<int>> model(kStacks);
    size_t total = 0;

    for (int step = 0; step < 5000; step++) {
        size_t index = gen() % kStacks;
        if (gen() % 2 == 0) {
            if (total == kSize) {
                EXPECT_THROW(ms.push(index, step), std::invalid_argument);
            }
            else {
                ms.push(index, step);
                model[index].push_back(step);
                total++;
            }
        }
        else {
            if (model[index].empty()) {
                EXPECT_THROW(ms.pop(index), std::invalid_argument);
            }
            else {
                EXPECT_EQ(ms.pop(index), model[index].back());
                model[index].pop_back();
                total--;
            }
        }
        EXPECT_EQ(ms.is_full(), total == kSize);
        for (size_t i = 0; i < kStacks; i++) {
            ASSERT_EQ(ms.count(i), model[i].size());
            if (!model[i].empty()) {
                ASSERT_EQ(ms.top(i), model[i].back());
            }
        }
    }
}