// Copyright 2026 Fomin Egor

#include <gtest/gtest.h>

#include <stdexcept>

#include "../lib_disjoint_set_union/disjoint_set_union.h"

TEST(DSUTest, EachElementIsItsOwnSetInitially) {
  DSU dsu(9);
  for (size_t i = 1; i <= 9; i++) {
    EXPECT_EQ(dsu.find(i), i);
  }
}

TEST(DSUTest, UniteMergesSets) {
  DSU dsu(9);
  dsu.unite(1, 5);
  EXPECT_EQ(dsu.find(1), dsu.find(5));
  EXPECT_NE(dsu.find(1), dsu.find(2));
}

TEST(DSUTest, SpecificationExample) {
  DSU dsu(9);
  dsu.unite(1, 5);
  dsu.unite(3, 6);
  dsu.unite(2, 6);
  dsu.unite(5, 2);
  size_t root = dsu.find(1);
  for (size_t i : {1, 2, 3, 5, 6}) {
    EXPECT_EQ(dsu.find(i), root);
  }
  EXPECT_EQ(dsu.find(4), 4u);
  EXPECT_EQ(dsu.find(7), 7u);
  EXPECT_EQ(dsu.find(8), 8u);
  EXPECT_EQ(dsu.find(9), 9u);
}

TEST(DSUTest, UniteIsTransitive) {
  DSU dsu(6);
  dsu.unite(1, 2);
  dsu.unite(3, 4);
  EXPECT_NE(dsu.find(1), dsu.find(3));
  dsu.unite(2, 4);
  EXPECT_EQ(dsu.find(1), dsu.find(3));
  EXPECT_EQ(dsu.find(1), dsu.find(4));
  EXPECT_NE(dsu.find(1), dsu.find(5));
}

TEST(DSUTest, UniteSameSetDoesNothing) {
  DSU dsu(4);
  dsu.unite(1, 2);
  size_t root = dsu.find(1);
  dsu.unite(1, 2);
  dsu.unite(2, 2);
  EXPECT_EQ(dsu.find(2), root);
  EXPECT_EQ(dsu.find(3), 3u);
}

TEST(DSUTest, HigherRankRootStaysRoot) {
  DSU dsu(4);
  dsu.unite(1, 2);  // корень 1, ранг 1
  dsu.unite(3, 1);  // 3 (ранг 0) подключается к корню 1
  dsu.unite(4, 3);
  EXPECT_EQ(dsu.find(1), 1u);
  EXPECT_EQ(dsu.find(2), 1u);
  EXPECT_EQ(dsu.find(3), 1u);
  EXPECT_EQ(dsu.find(4), 1u);
}

TEST(DSUTest, LongChainWorks) {
  const size_t n = 100000;
  DSU dsu(n);
  for (size_t i = 1; i < n; i++) {
    dsu.unite(i, i + 1);
  }
  size_t root = dsu.find(1);
  EXPECT_EQ(dsu.find(n), root);
  EXPECT_EQ(dsu.find(n / 2), root);
}

TEST(DSUTest, OutOfRangeThrows) {
  DSU dsu(5);
  EXPECT_THROW(dsu.find(0), std::out_of_range);
  EXPECT_THROW(dsu.find(6), std::out_of_range);
  EXPECT_THROW(dsu.unite(0, 1), std::out_of_range);
  EXPECT_THROW(dsu.unite(1, 6), std::out_of_range);
}

TEST(DSUTest, CopyIsIndependent) {
  DSU a(5);
  a.unite(1, 2);
  DSU b(a);
  b.unite(3, 4);
  EXPECT_EQ(b.find(1), b.find(2));
  EXPECT_NE(a.find(3), a.find(4));
  DSU c(2);
  c = a;
  c = c;
  EXPECT_EQ(c.find(1), c.find(2));
  c.unite(4, 5);
  EXPECT_NE(a.find(4), a.find(5));
}
