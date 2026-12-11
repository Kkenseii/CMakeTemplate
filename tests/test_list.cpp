// Copyright 2026 Fomin Egor

#include <gtest/gtest.h>

#include "../lib_list/list.h"

TEST(IteratorTest, DereferenceModifies) {
    List<int> l;
    l.push_back(1);
    *l.begin() = 9;
    EXPECT_EQ(9, l.front());
}

TEST(IteratorTest, PrefixAndPostfix) {
    List<int> l;
    l.push_back(1);
    l.push_back(2);
    l.push_back(3);
    List<int>::iterator it = l.begin();
    EXPECT_EQ(2, *(++it));
    List<int>::iterator old = it++;
    EXPECT_EQ(2, *old);
    EXPECT_EQ(3, *it);
}

TEST(IteratorTest, PlusAndPlusEquals) {
    List<int> l;
    for (int i = 0; i < 5; ++i) {
        l.push_back(i);
    }
    List<int>::iterator it = l.begin();
    it += 2;
    EXPECT_EQ(2, *it);
    EXPECT_EQ(4, *(it + 2));
    EXPECT_TRUE(it + 3 == l.end());
}

TEST(IteratorTest, AssignAndCompare) {
    List<int> l;
    l.push_back(1);
    List<int>::iterator a = l.begin();
    List<int>::iterator b;
    b = a;
    EXPECT_TRUE(a == b);
    ++b;
    EXPECT_TRUE(a != b);
    EXPECT_TRUE(b == l.end());
}

TEST(IteratorTest, EmptyBeginEqualsEnd) {
    List<int> l;
    EXPECT_TRUE(l.begin() == l.end());
}
