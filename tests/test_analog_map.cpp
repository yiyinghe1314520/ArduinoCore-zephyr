/*
 * Copyright (c) Arduino s.r.l. and/or its affiliated companies
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <gtest/gtest.h>
#include <cstdint>

/*
 * Test the map64 helper function from wiring_analog.cpp.
 * Re-implemented here since the original file depends on Zephyr.
 */
namespace analog_under_test {

uint32_t map64(uint32_t x, uint32_t in_min, uint32_t in_max, uint32_t out_min, uint32_t out_max) {
	return ((uint64_t)(x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min);
}

} // namespace analog_under_test

using analog_under_test::map64;

class AnalogMapTest : public ::testing::Test {};

TEST_F(AnalogMapTest, IdentityMapping) {
	// map 50 from [0,100] to [0,100] -> 50
	EXPECT_EQ(map64(50, 0, 100, 0, 100), 50u);
}

TEST_F(AnalogMapTest, ScaleUp) {
	// map 50 from [0,100] to [0,1000] -> 500
	EXPECT_EQ(map64(50, 0, 100, 0, 1000), 500u);
}

TEST_F(AnalogMapTest, ScaleDown) {
	// map 500 from [0,1000] to [0,100] -> 50
	EXPECT_EQ(map64(500, 0, 1000, 0, 100), 50u);
}

TEST_F(AnalogMapTest, MinimumInput) {
	// map in_min from [0,255] to [0,1023] -> 0
	EXPECT_EQ(map64(0, 0, 255, 0, 1023), 0u);
}

TEST_F(AnalogMapTest, MaximumInput) {
	// map in_max from [0,255] to [0,1023] -> 1023
	EXPECT_EQ(map64(255, 0, 255, 0, 1023), 1023u);
}

TEST_F(AnalogMapTest, MidpointMapping) {
	// map 127 from [0,255] to [0,1023] -> ~509
	uint32_t result = map64(127, 0, 255, 0, 1023);
	EXPECT_EQ(result, 509u);
}

TEST_F(AnalogMapTest, NonZeroOutputMin) {
	// map 50 from [0,100] to [100,200] -> 150
	EXPECT_EQ(map64(50, 0, 100, 100, 200), 150u);
}

TEST_F(AnalogMapTest, NonZeroInputMin) {
	// map 150 from [100,200] to [0,1000] -> 500
	EXPECT_EQ(map64(150, 100, 200, 0, 1000), 500u);
}

TEST_F(AnalogMapTest, LargeValues_NoOverflow) {
	// This test verifies that the 64-bit intermediate prevents overflow.
	// map 128 from [0,255] to [0,4294967295] should not overflow
	uint32_t result = map64(128, 0, 255, 0, UINT32_MAX);
	// Expected: (128 * 4294967295) / 255 ≈ 2155905151
	EXPECT_GT(result, 2000000000u);
	EXPECT_LT(result, 2200000000u);
}

TEST_F(AnalogMapTest, PWMMapping_8bitTo16bit) {
	// Common use: 8-bit PWM value to 16-bit period
	// map 128 from [0,255] to [0,65535] -> ~32896
	uint32_t result = map64(128, 0, 255, 0, 65535);
	EXPECT_EQ(result, 32896u);
}

TEST_F(AnalogMapTest, ADCResolutionMapping_10bitTo12bit) {
	// map 512 from [0,1023] to [0,4095]
	// = (512 * 4095) / 1023 = 2096640 / 1023 = 2049 (integer division)
	uint32_t result = map64(512, 0, 1023, 0, 4095);
	EXPECT_EQ(result, 2049u);
}

TEST_F(AnalogMapTest, ZeroRange) {
	// map in_min to any output range -> out_min
	EXPECT_EQ(map64(0, 0, 100, 500, 1000), 500u);
}

TEST_F(AnalogMapTest, OutputSameMinMax) {
	// out_min == out_max -> always returns out_min
	EXPECT_EQ(map64(50, 0, 100, 42, 42), 42u);
}
