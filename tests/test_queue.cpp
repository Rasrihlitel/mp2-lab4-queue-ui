#include "../queue/Queue.h"
#include "gtest.h"

TEST(Queue, can_create_queue_with_positive_length) {
	ASSERT_NO_THROW(Queue<int> q(3));
}

TEST(Queue, throws_when_create_queue_with_negative_length) {
	ASSERT_ANY_THROW(Queue<int> q(-3));
}

TEST(Queue, throws_when_create_queue_with_zero_length) {
	ASSERT_ANY_THROW(Queue<int> q(0));
}

TEST(Queue, new_queue_is_empty) {
	Queue<int> a(5);
	EXPECT_EQ(0, a.getSize());
	EXPECT_TRUE(a.isEmpty());
	EXPECT_FALSE(a.isFull());
}

TEST(Queue, can_get_capacity) {
	Queue<int> a(5);
	EXPECT_EQ(5, a.getCapacity());
}

TEST(Queue, can_push_and_pop_element) {
	Queue<int> st(5);
	st.push(10);
	EXPECT_EQ(10, st.pop());
}

TEST(Queue, pop_returns_elements_in_fifo_order) {
	Queue<int> a(5);
	a.push(1);
	a.push(2);
	a.push(3);
	EXPECT_EQ(1, a.pop());
	EXPECT_EQ(2, a.pop());
	EXPECT_EQ(3, a.pop());
}

TEST(Queue, can_get_size) {
	Queue<int> a(5);
	a.push(1);
	a.push(2);
	a.push(3);
	EXPECT_EQ(3, a.getSize());
	a.pop();
	EXPECT_EQ(2, a.getSize());
}

TEST(Queue, can_get_front) {
	Queue<int> a(5);
	a.push(1);
	EXPECT_EQ(1, a.front());
}

TEST(Queue, can_get_back) {
	Queue<int> a(2);
	a.push(1);
	a.push(10);
	EXPECT_EQ(10, a.back());
}

TEST(Queue, can_get_element_by_at) {
	Queue<int> a(5);
	a.push(10);
	a.push(20);
	a.push(30);
	EXPECT_EQ(10, a.at(0));
	EXPECT_EQ(20, a.at(1));
	EXPECT_EQ(30, a.at(2));
}

TEST(Queue, throws_when_at_negative_index) {
	Queue<int> a(5);
	a.push(1);
	a.push(2);
	ASSERT_ANY_THROW(a.at(-1));
}

TEST(Queue, throws_when_at_index_out_of_range) {
	Queue<int> a(5);
	a.push(1);
	a.push(2);
	ASSERT_ANY_THROW(a.at(2));
}

TEST(Queue, throws_when_front_from_empty) {
	Queue<int> a(5);
	ASSERT_ANY_THROW(a.front());
}

TEST(Queue, throws_when_back_from_empty) {
	Queue<int> a(5);
	ASSERT_ANY_THROW(a.back());
}

TEST(Queue, can_create_copied_queue) {
	Queue<int> a(10);
	ASSERT_NO_THROW(Queue<int> b(a));
}

TEST(Queue, copied_queue_is_equal_to_source_one) {
	Queue<int> a(5);
	for (int i = 0; i < 5; i++) {
		a.push(i);
	}
	Queue<int> b(a);
	ASSERT_TRUE(a == b);
}

TEST(Queue, copied_queue_has_its_own_memory) {
	Queue<int> a(5);
	for (int i = 0; i < 5; i++) {
		a.push(i);
	}
	Queue<int> b(a);
	a.pop();
	a.push(100);
	ASSERT_TRUE(0 == b.pop());
	EXPECT_EQ(4, b.getSize());
}

TEST(Queue, can_assign_queue_to_itself) {
	Queue<int> a(5);
	for (int i = 0; i < 5; i++) {
		a.push(i);
	}
	ASSERT_NO_THROW(a = a);
	EXPECT_EQ(5, a.getSize());
	for (int i = 0; i < 5; i++) {
		EXPECT_EQ(i, a.pop());
	}
}

TEST(Queue, can_assign_queue_with_equal_size) {
	Queue<int> a(5);
	for (int i = 0; i < 5; i++) {
		a.push(i);
	}
	Queue<int> b(5);
	for (int i = 0; i < 3; i++) {
		b.push(i);
	}
	a = b;
	ASSERT_TRUE(a == b);
	EXPECT_EQ(b.getSize(), a.getSize());
	EXPECT_EQ(b.getCapacity(), a.getCapacity());
}

TEST(Queue, assign_operator_change_queue_size) {
	Queue<int> a(5);
	for (int i = 0; i < 5; i++) {
		a.push(i);
	}
	Queue<int> b(3);
	for (int i = 0; i < 3; i++) {
		b.push(i);
	}
	b = a;
	EXPECT_EQ(5, b.getCapacity());
	EXPECT_EQ(5, b.getSize());
	ASSERT_TRUE(a == b);
}

TEST(Queue, can_assign_queue_of_different_size) {
	Queue<int> a(5);
	for (int i = 0; i < 5; i++) {
		a.push(i);
	}
	Queue<int> b(3);
	for (int i = 0; i < 3; i++) {
		b.push(i);
	}
	b = a;
	EXPECT_EQ(5, b.getCapacity());
	ASSERT_TRUE(a == b);
}

TEST(Queue, compare_equal_queue_return_true) {
	Queue<int> a(5);
	for (int i = 0; i < 5; i++) {
		a.push(i);
	}
	Queue<int> b(5);
	for (int i = 0; i < 5; i++) {
		b.push(i);
	}
	ASSERT_TRUE(a == b);
}

TEST(Queue, compare_queue_with_itself_return_true) {
	Queue<int> a(5);
	for (int i = 0; i < 5; i++) {
		a.push(i);
	}
	ASSERT_TRUE(a == a);
}

TEST(Queue, queue_with_different_size_are_not_equal) {
	Queue<int> a(5);
	for (int i = 0; i < 5; i++) {
		a.push(i);
	}
	Queue<int> b(3);
	for (int i = 0; i < 3; i++) {
		b.push(i);
	}
	ASSERT_TRUE(a != b);
}

TEST(Queue, queues_with_same_size_different_elements_are_not_equal) {
	Queue<int> a(5);
	Queue<int> b(5);
	a.push(1); a.push(2); a.push(3);
	b.push(1); a.pop();
	a.push(2); a.push(3);
	b.push(4);
	ASSERT_FALSE(a == b);
	ASSERT_TRUE(a != b);
}

TEST(Queue, can_wrap_around_buffer) {
	Queue<int> a(3);
	a.push(1);
	a.push(2);
	a.push(3);
	EXPECT_EQ(1, a.pop());
	a.push(4);
	EXPECT_EQ(3, a.getSize());
	EXPECT_TRUE(a.isFull());
	EXPECT_EQ(2, a.pop());
	EXPECT_EQ(3, a.pop());
	EXPECT_EQ(4, a.pop());
	EXPECT_TRUE(a.isEmpty());
}

TEST(Queue, clear_makes_queue_empty_and_reusable) {
	Queue<int> a(3);
	a.push(1);
	a.push(2);
	a.push(3);
	a.pop();
	a.push(4);
	a.clear();
	EXPECT_TRUE(a.isEmpty());
	EXPECT_EQ(0, a.getSize());
	EXPECT_EQ(3, a.getCapacity());
	EXPECT_FALSE(a.isFull());
	a.push(7);
	a.push(8);
	a.push(9);
	EXPECT_EQ(7, a.pop());
	EXPECT_EQ(8, a.pop());
	EXPECT_EQ(9, a.pop());
}

TEST(Queue, empty_queue_after_delete_last_element) {
	Queue<int> a(5);
	a.push(10);
	a.pop();
	ASSERT_TRUE(a.isEmpty());
}

TEST(Queue, queue_is_full_after_filling) {
	Queue<int> a(5);
	for (int i = 0; i < 5; i++) {
		a.push(i);
	}
	ASSERT_TRUE(a.isFull());
	ASSERT_FALSE(a.isEmpty());
}

TEST(Queue, can_completely_fill_and_completely_clean) {
	Queue<int> a(10);
	for (int i = 0; i < 10; i++) {
		a.push(i);
	}
	EXPECT_EQ(true, a.isFull());
	for (int i = 10; i >= 1; i--) {
		a.pop();
	}
	EXPECT_EQ(true, a.isEmpty());
}

TEST(Queue, throws_when_pop_from_empty) {
	Queue<int> a(5);
	ASSERT_ANY_THROW(a.pop());
}

TEST(Queue, throws_when_push_to_full) {
	Queue<int> a(5);
	for (int i = 0; i < 5; i++) {
		a.push(i);
	}
	ASSERT_ANY_THROW(a.push(100));
	EXPECT_EQ(5, a.getSize());
	EXPECT_EQ(0, a.front());
}
