/*
 * Copyright (c) Arduino s.r.l. and/or its affiliated companies
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <gtest/gtest.h>
#include <cstring>

extern "C" {
#include <ea_malloc.h>
}

class EaMallocTest : public ::testing::Test {
protected:
	// Use a reasonably large buffer for memory pool
	static constexpr size_t POOL_SIZE = 4096;
	alignas(sizeof(void *)) uint8_t pool[POOL_SIZE];

	void SetUp() override {
		memset(pool, 0, POOL_SIZE);
		malloc_addblock(pool, POOL_SIZE);
	}
};

TEST_F(EaMallocTest, BasicAllocation) {
	void *ptr = ea_malloc(64);
	ASSERT_NE(ptr, nullptr);
	// Verify we can write to the allocated memory
	memset(ptr, 0xAB, 64);
}

TEST_F(EaMallocTest, ZeroSizeReturnsNull) {
	void *ptr = ea_malloc(0);
	EXPECT_EQ(ptr, nullptr);
}

TEST_F(EaMallocTest, AllocateAndFree) {
	void *ptr = ea_malloc(128);
	ASSERT_NE(ptr, nullptr);
	memset(ptr, 0xCD, 128);
	ea_free(ptr);
	// After free, we should be able to allocate again
	void *ptr2 = ea_malloc(128);
	EXPECT_NE(ptr2, nullptr);
}

TEST_F(EaMallocTest, FreeNull) {
	// Should not crash
	ea_free(nullptr);
}

TEST_F(EaMallocTest, MultipleAllocations) {
	void *ptrs[10];
	for (int i = 0; i < 10; i++) {
		ptrs[i] = ea_malloc(32);
		ASSERT_NE(ptrs[i], nullptr) << "Allocation " << i << " failed";
	}
	// All pointers should be different
	for (int i = 0; i < 10; i++) {
		for (int j = i + 1; j < 10; j++) {
			EXPECT_NE(ptrs[i], ptrs[j]);
		}
	}
}

TEST_F(EaMallocTest, AllocationsDoNotOverlap) {
	void *p1 = ea_malloc(64);
	void *p2 = ea_malloc(64);
	ASSERT_NE(p1, nullptr);
	ASSERT_NE(p2, nullptr);

	// Write patterns and verify they don't interfere
	memset(p1, 0xAA, 64);
	memset(p2, 0xBB, 64);

	uint8_t *b1 = static_cast<uint8_t *>(p1);
	uint8_t *b2 = static_cast<uint8_t *>(p2);

	for (int i = 0; i < 64; i++) {
		EXPECT_EQ(b1[i], 0xAA);
		EXPECT_EQ(b2[i], 0xBB);
	}
}

TEST_F(EaMallocTest, ExhaustMemory) {
	// Allocate until we run out
	void *ptr;
	int count = 0;
	while ((ptr = ea_malloc(256)) != nullptr) {
		count++;
		if (count > 1000) {
			break; // Safety limit
		}
	}
	EXPECT_GT(count, 0);
	// Eventually we should get NULL
	EXPECT_EQ(ptr, nullptr);
}

TEST_F(EaMallocTest, ReuseAfterFree) {
	// Allocate a large block that uses most of the pool
	void *large = ea_malloc(2048);
	ASSERT_NE(large, nullptr);

	// This should fail (not enough room)
	void *second_large = ea_malloc(2048);
	EXPECT_EQ(second_large, nullptr);

	// Free the first block
	ea_free(large);

	// Now we should be able to allocate again
	void *realloc = ea_malloc(2048);
	EXPECT_NE(realloc, nullptr);
}

TEST_F(EaMallocTest, Defragmentation) {
	// Allocate two adjacent blocks
	void *p1 = ea_malloc(64);
	void *p2 = ea_malloc(64);
	ASSERT_NE(p1, nullptr);
	ASSERT_NE(p2, nullptr);

	// Free both - they should be merged (defragmented)
	ea_free(p1);
	ea_free(p2);

	// After defragmentation, we should be able to allocate a larger block
	// that wouldn't fit in either freed slot individually
	void *large = ea_malloc(POOL_SIZE - 256);
	EXPECT_NE(large, nullptr);
}

TEST_F(EaMallocTest, AlignedAllocation) {
	void *ptr = ea_malloc(1);
	ASSERT_NE(ptr, nullptr);
	// Pointer should be aligned to sizeof(void*)
	EXPECT_EQ(reinterpret_cast<uintptr_t>(ptr) % sizeof(void *), 0u);
}

TEST_F(EaMallocTest, MultipleAllocAndFreePattern) {
	// Allocate, free some, allocate more - tests free list management
	void *a = ea_malloc(100);
	void *b = ea_malloc(100);
	void *c = ea_malloc(100);
	ASSERT_NE(a, nullptr);
	ASSERT_NE(b, nullptr);
	ASSERT_NE(c, nullptr);

	ea_free(b); // Free middle block

	void *d = ea_malloc(50);
	EXPECT_NE(d, nullptr); // Should reuse freed middle block

	ea_free(a);
	ea_free(c);
	ea_free(d);
}

TEST_F(EaMallocTest, SmallAllocations) {
	// Test minimum allocation behavior
	void *p1 = ea_malloc(1);
	void *p2 = ea_malloc(1);
	ASSERT_NE(p1, nullptr);
	ASSERT_NE(p2, nullptr);
	EXPECT_NE(p1, p2);

	// Write to allocated byte
	*static_cast<uint8_t *>(p1) = 0xFF;
	*static_cast<uint8_t *>(p2) = 0x00;
	EXPECT_EQ(*static_cast<uint8_t *>(p1), 0xFF);
	EXPECT_EQ(*static_cast<uint8_t *>(p2), 0x00);
}
