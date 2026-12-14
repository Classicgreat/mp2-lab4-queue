#include "../include/queue.hpp"
#include <gtest/gtest.h>

TEST(QueueTest, CanCreateEmptyQueue) {
  EXPECT_NO_THROW(Queue<int> q);
  Queue<int> q;
  EXPECT_TRUE(q.isEmpty());
}

TEST(QueueTest, CanCreateWithSize) { EXPECT_NO_THROW(Queue<int> q(30)); }

TEST(QueueTest, CantCreateWithNegSize) { EXPECT_ANY_THROW(Queue<int> q(-1)); }

TEST(QueueTest, PushingObj) {
  Queue<int> q(5);

  q.push(1);

  EXPECT_FALSE(q.isEmpty());
}

TEST(QueueTest, PopingObj) {
  Queue<int> q;

  q.push(1);
  EXPECT_FALSE(q.isEmpty());

  q.pop();
  EXPECT_TRUE(q.isEmpty());
}

TEST(QueueTest, CleaningQueue) {
  Queue<int> q;

  EXPECT_TRUE(q.isEmpty());

  q.push(1);

  EXPECT_FALSE(q.isEmpty());

  q.clear();

  EXPECT_TRUE(q.isEmpty());
}

TEST(QueueTest, CantPopEmptyQueue) {
  Queue<int> q;

  ASSERT_ANY_THROW(q.pop());
}

TEST(QueueTest, CantPushThroughLimit) {
  Queue<int> q(3);

  q.push(1);
  q.push(2);
  q.push(3);

  EXPECT_TRUE(q.isFull());
  ASSERT_ANY_THROW(q.push(4));
}

TEST(QueueTest, CopyConstructor) {
  Queue<int> q1(5);
  q1.push(1);
  q1.push(2);
  q1.push(3);

  Queue<int> q2(q1);
  EXPECT_FALSE(q2.isEmpty());

  EXPECT_EQ(q1, q2);
  for (int i = 0; i < 3; ++i) {
    EXPECT_EQ(q1.pop(), q2.pop());
  }
  EXPECT_TRUE(q2.isEmpty());
}

TEST(QueueTest, EqOperator) {
  Queue<int> q1(5), q2;
  q1.push(1);
  q1.push(2);
  q1.push(3);

  q2 = q1;
  EXPECT_FALSE(q2.isEmpty());

  EXPECT_EQ(q1, q2);
  for (int i = 0; i < 3; ++i) {
    EXPECT_EQ(q1.pop(), q2.pop());
  }
  EXPECT_TRUE(q2.isEmpty());
}
