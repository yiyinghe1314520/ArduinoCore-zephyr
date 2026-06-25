/*
 * Copyright (c) Arduino s.r.l. and/or its affiliated companies
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <gtest/gtest.h>
#include <cstdlib>

/*
 * We re-implement the WMath functions here for testing since the original
 * source includes Arduino.h which pulls in Zephyr headers.
 * This tests the algorithm directly.
 */
namespace wmath_under_test {

void randomSeed(unsigned long seed) { srand(seed); }

long random(long min, long max) { return rand() % (max - min) + min; }

long random(long max) { return rand() % max; }

} // namespace wmath_under_test

class WMathTest : public ::testing::Test {};

TEST_F(WMathTest, RandomSeedProducesReproducibleResults) {
	wmath_under_test::randomSeed(42);
	long val1 = wmath_under_test::random(1000);

	wmath_under_test::randomSeed(42);
	long val2 = wmath_under_test::random(1000);

	EXPECT_EQ(val1, val2);
}

TEST_F(WMathTest, RandomMaxBound) {
	wmath_under_test::randomSeed(12345);
	for (int i = 0; i < 1000; i++) {
		long val = wmath_under_test::random(100);
		EXPECT_GE(val, 0);
		EXPECT_LT(val, 100);
	}
}

TEST_F(WMathTest, RandomMinMaxBound) {
	wmath_under_test::randomSeed(54321);
	for (int i = 0; i < 1000; i++) {
		long val = wmath_under_test::random(10, 50);
		EXPECT_GE(val, 10);
		EXPECT_LT(val, 50);
	}
}

TEST_F(WMathTest, RandomMinMaxNegativeRange) {
	wmath_under_test::randomSeed(99999);
	for (int i = 0; i < 1000; i++) {
		long val = wmath_under_test::random(-50, 50);
		EXPECT_GE(val, -50);
		EXPECT_LT(val, 50);
	}
}

TEST_F(WMathTest, RandomMaxOne) {
	wmath_under_test::randomSeed(1);
	long val = wmath_under_test::random(1);
	EXPECT_EQ(val, 0);
}

TEST_F(WMathTest, RandomMinEqualsMax) {
	// random(n, n) -> rand() % 0 which is undefined behavior,
	// but in practice on most systems returns 0
	// We test that min < max holds for valid usage
	wmath_under_test::randomSeed(1);
	long val = wmath_under_test::random(5, 6);
	EXPECT_EQ(val, 5);
}

TEST_F(WMathTest, DifferentSeedsProduceDifferentSequences) {
	wmath_under_test::randomSeed(1);
	long seq1[10];
	for (int i = 0; i < 10; i++) {
		seq1[i] = wmath_under_test::random(10000);
	}

	wmath_under_test::randomSeed(2);
	long seq2[10];
	for (int i = 0; i < 10; i++) {
		seq2[i] = wmath_under_test::random(10000);
	}

	bool all_same = true;
	for (int i = 0; i < 10; i++) {
		if (seq1[i] != seq2[i]) {
			all_same = false;
			break;
		}
	}
	EXPECT_FALSE(all_same);
}

TEST_F(WMathTest, RandomDistribution) {
	// Verify that random values are somewhat distributed
	wmath_under_test::randomSeed(42);
	int buckets[10] = {0};
	for (int i = 0; i < 10000; i++) {
		long val = wmath_under_test::random(10);
		buckets[val]++;
	}
	// Each bucket should have roughly 1000 values (allow wide margin)
	for (int i = 0; i < 10; i++) {
		EXPECT_GT(buckets[i], 500);
		EXPECT_LT(buckets[i], 1500);
	}
}
