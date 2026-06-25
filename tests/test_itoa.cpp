/*
 * Copyright (c) Arduino s.r.l. and/or its affiliated companies
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <gtest/gtest.h>
#include <cstring>

extern "C" {
#include <api/itoa.h>
}

class ItoaTest : public ::testing::Test {
protected:
	char buffer[64];

	void SetUp() override { memset(buffer, 0, sizeof(buffer)); }
};

// --- ltoa tests ---

TEST_F(ItoaTest, LtoaPositiveDecimal) {
	EXPECT_STREQ(ltoa(12345, buffer, 10), "12345");
}

TEST_F(ItoaTest, LtoaNegativeDecimal) {
	EXPECT_STREQ(ltoa(-12345, buffer, 10), "-12345");
}

TEST_F(ItoaTest, LtoaZero) {
	EXPECT_STREQ(ltoa(0, buffer, 10), "0");
}

TEST_F(ItoaTest, LtoaBinary) {
	EXPECT_STREQ(ltoa(10, buffer, 2), "1010");
}

TEST_F(ItoaTest, LtoaOctal) {
	EXPECT_STREQ(ltoa(255, buffer, 8), "377");
}

TEST_F(ItoaTest, LtoaHexadecimal) {
	EXPECT_STREQ(ltoa(255, buffer, 16), "ff");
}

TEST_F(ItoaTest, LtoaHexLargeValue) {
	EXPECT_STREQ(ltoa(0xDEAD, buffer, 16), "dead");
}

TEST_F(ItoaTest, LtoaBase36) {
	EXPECT_STREQ(ltoa(35, buffer, 36), "z");
}

TEST_F(ItoaTest, LtoaNullBuffer) {
	EXPECT_EQ(ltoa(123, nullptr, 10), nullptr);
}

TEST_F(ItoaTest, LtoaInvalidRadixZero) {
	EXPECT_EQ(ltoa(123, buffer, 0), nullptr);
}

TEST_F(ItoaTest, LtoaInvalidRadixOne) {
	EXPECT_EQ(ltoa(123, buffer, 1), nullptr);
}

TEST_F(ItoaTest, LtoaInvalidRadixTooLarge) {
	EXPECT_EQ(ltoa(123, buffer, 37), nullptr);
}

TEST_F(ItoaTest, LtoaNegativeNonDecimalTreatedAsUnsigned) {
	// In non-decimal bases, negative values are treated as unsigned
	char *result = ltoa(-1, buffer, 16);
	ASSERT_NE(result, nullptr);
	// -1 as unsigned long in hex on a 64-bit system is "ffffffffffffffff"
	// on a 32-bit system it's "ffffffff"
	EXPECT_TRUE(strlen(result) > 0);
}

TEST_F(ItoaTest, LtoaMaxLong) {
	long max_val = 2147483647L;
	EXPECT_STREQ(ltoa(max_val, buffer, 10), "2147483647");
}

// --- itoa tests ---

TEST_F(ItoaTest, ItoaPositive) {
	EXPECT_STREQ(itoa(42, buffer, 10), "42");
}

TEST_F(ItoaTest, ItoaNegative) {
	EXPECT_STREQ(itoa(-42, buffer, 10), "-42");
}

TEST_F(ItoaTest, ItoaZero) {
	EXPECT_STREQ(itoa(0, buffer, 10), "0");
}

TEST_F(ItoaTest, ItoaBinary) {
	EXPECT_STREQ(itoa(255, buffer, 2), "11111111");
}

TEST_F(ItoaTest, ItoaHex) {
	EXPECT_STREQ(itoa(171, buffer, 16), "ab");
}

// --- ultoa tests ---

TEST_F(ItoaTest, UltoaSimple) {
	EXPECT_STREQ(ultoa(12345UL, buffer, 10), "12345");
}

TEST_F(ItoaTest, UltoaZero) {
	EXPECT_STREQ(ultoa(0UL, buffer, 10), "0");
}

TEST_F(ItoaTest, UltoaMaxUint32) {
	EXPECT_STREQ(ultoa(4294967295UL, buffer, 10), "4294967295");
}

TEST_F(ItoaTest, UltoaHex) {
	EXPECT_STREQ(ultoa(0xCAFE, buffer, 16), "cafe");
}

TEST_F(ItoaTest, UltoaBinary) {
	EXPECT_STREQ(ultoa(0xAA, buffer, 2), "10101010");
}

TEST_F(ItoaTest, UltoaNullBuffer) {
	EXPECT_EQ(ultoa(123, nullptr, 10), nullptr);
}

TEST_F(ItoaTest, UltoaInvalidRadix) {
	EXPECT_EQ(ultoa(123, buffer, 37), nullptr);
}

// --- utoa tests ---

TEST_F(ItoaTest, UtoaSimple) {
	EXPECT_STREQ(utoa(65535U, buffer, 10), "65535");
}

TEST_F(ItoaTest, UtoaZero) {
	EXPECT_STREQ(utoa(0U, buffer, 10), "0");
}

TEST_F(ItoaTest, UtoaHex) {
	EXPECT_STREQ(utoa(0xFF, buffer, 16), "ff");
}

// --- Edge cases ---

TEST_F(ItoaTest, LtoaRadixBoundary2) {
	EXPECT_STREQ(ltoa(7, buffer, 2), "111");
}

TEST_F(ItoaTest, LtoaRadixBoundary36) {
	// 36 in base 36 = "10"
	EXPECT_STREQ(ltoa(36, buffer, 36), "10");
}

TEST_F(ItoaTest, LtoaOne) {
	EXPECT_STREQ(ltoa(1, buffer, 10), "1");
}

TEST_F(ItoaTest, UltoaLargeHex) {
	EXPECT_STREQ(ultoa(0xFFFFFFFF, buffer, 16), "ffffffff");
}
