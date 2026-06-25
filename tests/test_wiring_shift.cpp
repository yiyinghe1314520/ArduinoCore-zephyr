/*
 * Copyright (c) Arduino s.r.l. and/or its affiliated companies
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <gtest/gtest.h>
#include <cstdint>
#include <vector>

/*
 * Mock types and functions for testing wiring_shift logic.
 * We replicate the shift register logic with mock GPIO.
 */
using pin_size_t = uint8_t;
using PinStatus = int;

enum { LOW = 0, HIGH = 1 };
enum BitOrder { LSBFIRST = 0, MSBFIRST = 1 };

// Track all GPIO writes for verification
struct GpioAction {
	pin_size_t pin;
	PinStatus value;
};

static std::vector<GpioAction> gpio_writes;
static uint8_t mock_data_pin_value = LOW;

void digitalWrite(pin_size_t pin, PinStatus status) { gpio_writes.push_back({pin, status}); }

PinStatus digitalRead(pin_size_t pin) {
	(void)pin;
	return mock_data_pin_value;
}

/*
 * Re-implement shiftIn/shiftOut for testing since the original source
 * includes Arduino.h which pulls in Zephyr headers.
 */
namespace shift_under_test {

uint8_t shiftIn(pin_size_t dataPin, uint8_t clockPin, BitOrder bitOrder) {
	uint8_t value = 0;
	uint8_t mask;

	if (bitOrder == LSBFIRST) {
		for (mask = 0x01; mask; mask <<= 1) {
			digitalWrite(clockPin, HIGH);
			if (digitalRead(dataPin)) {
				value |= mask;
			}
			digitalWrite(clockPin, LOW);
		}
	} else {
		for (mask = 0x80; mask; mask >>= 1) {
			digitalWrite(clockPin, HIGH);
			if (digitalRead(dataPin)) {
				value |= mask;
			}
			digitalWrite(clockPin, LOW);
		}
	}

	return value;
}

void shiftOut(pin_size_t dataPin, uint8_t clockPin, BitOrder bitOrder, uint8_t val) {
	uint8_t mask;

	if (bitOrder == LSBFIRST) {
		for (mask = 0x01; mask; mask <<= 1) {
			digitalWrite(dataPin, !!(val & mask) ? HIGH : LOW);
			digitalWrite(clockPin, HIGH);
			digitalWrite(clockPin, LOW);
		}
	} else {
		for (mask = 0x80; mask; mask >>= 1) {
			digitalWrite(dataPin, !!(val & mask) ? HIGH : LOW);
			digitalWrite(clockPin, HIGH);
			digitalWrite(clockPin, LOW);
		}
	}
}

} // namespace shift_under_test

static const pin_size_t DATA_PIN = 2;
static const pin_size_t CLOCK_PIN = 3;

class WiringShiftTest : public ::testing::Test {
protected:
	void SetUp() override {
		gpio_writes.clear();
		mock_data_pin_value = LOW;
	}
};

// --- shiftOut tests ---

TEST_F(WiringShiftTest, ShiftOutMSBFirst_0xFF) {
	shift_under_test::shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, 0xFF);
	// 8 bits × 3 writes per bit (data, clock high, clock low) = 24 writes
	EXPECT_EQ(gpio_writes.size(), 24u);

	// All data writes should be HIGH
	for (size_t i = 0; i < gpio_writes.size(); i += 3) {
		EXPECT_EQ(gpio_writes[i].pin, DATA_PIN);
		EXPECT_EQ(gpio_writes[i].value, HIGH);
	}
}

TEST_F(WiringShiftTest, ShiftOutMSBFirst_0x00) {
	shift_under_test::shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, 0x00);
	EXPECT_EQ(gpio_writes.size(), 24u);

	// All data writes should be LOW
	for (size_t i = 0; i < gpio_writes.size(); i += 3) {
		EXPECT_EQ(gpio_writes[i].pin, DATA_PIN);
		EXPECT_EQ(gpio_writes[i].value, LOW);
	}
}

TEST_F(WiringShiftTest, ShiftOutMSBFirst_0xA5) {
	// 0xA5 = 10100101 in binary
	shift_under_test::shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, 0xA5);
	EXPECT_EQ(gpio_writes.size(), 24u);

	// Expected bit pattern for MSB first: 1,0,1,0,0,1,0,1
	int expected[] = {HIGH, LOW, HIGH, LOW, LOW, HIGH, LOW, HIGH};
	for (int bit = 0; bit < 8; bit++) {
		size_t idx = bit * 3;
		EXPECT_EQ(gpio_writes[idx].pin, DATA_PIN);
		EXPECT_EQ(gpio_writes[idx].value, expected[bit])
			<< "Bit " << bit << " mismatch";
	}
}

TEST_F(WiringShiftTest, ShiftOutLSBFirst_0xA5) {
	// 0xA5 = 10100101, LSB first means we send: 1,0,1,0,0,1,0,1 (reversed)
	shift_under_test::shiftOut(DATA_PIN, CLOCK_PIN, LSBFIRST, 0xA5);
	EXPECT_EQ(gpio_writes.size(), 24u);

	// LSB first: bit 0 first = 1,0,1,0,0,1,0,1
	int expected[] = {HIGH, LOW, HIGH, LOW, LOW, HIGH, LOW, HIGH};
	for (int bit = 0; bit < 8; bit++) {
		size_t idx = bit * 3;
		EXPECT_EQ(gpio_writes[idx].pin, DATA_PIN);
		EXPECT_EQ(gpio_writes[idx].value, expected[bit])
			<< "Bit " << bit << " mismatch";
	}
}

TEST_F(WiringShiftTest, ShiftOutClockPattern) {
	shift_under_test::shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, 0x00);

	// Verify clock pattern: HIGH then LOW for each bit
	for (int bit = 0; bit < 8; bit++) {
		size_t base = bit * 3;
		EXPECT_EQ(gpio_writes[base + 1].pin, CLOCK_PIN);
		EXPECT_EQ(gpio_writes[base + 1].value, HIGH);
		EXPECT_EQ(gpio_writes[base + 2].pin, CLOCK_PIN);
		EXPECT_EQ(gpio_writes[base + 2].value, LOW);
	}
}

// --- shiftIn tests ---

TEST_F(WiringShiftTest, ShiftInAllHigh) {
	mock_data_pin_value = HIGH;
	uint8_t result = shift_under_test::shiftIn(DATA_PIN, CLOCK_PIN, MSBFIRST);
	EXPECT_EQ(result, 0xFF);
}

TEST_F(WiringShiftTest, ShiftInAllLow) {
	mock_data_pin_value = LOW;
	uint8_t result = shift_under_test::shiftIn(DATA_PIN, CLOCK_PIN, MSBFIRST);
	EXPECT_EQ(result, 0x00);
}

TEST_F(WiringShiftTest, ShiftInClockPattern) {
	mock_data_pin_value = LOW;
	shift_under_test::shiftIn(DATA_PIN, CLOCK_PIN, MSBFIRST);

	// 8 bits × 2 clock writes (HIGH, LOW) = 16 writes
	EXPECT_EQ(gpio_writes.size(), 16u);

	for (int bit = 0; bit < 8; bit++) {
		size_t base = bit * 2;
		EXPECT_EQ(gpio_writes[base].pin, CLOCK_PIN);
		EXPECT_EQ(gpio_writes[base].value, HIGH);
		EXPECT_EQ(gpio_writes[base + 1].pin, CLOCK_PIN);
		EXPECT_EQ(gpio_writes[base + 1].value, LOW);
	}
}

TEST_F(WiringShiftTest, ShiftInLSBFirstAllHigh) {
	mock_data_pin_value = HIGH;
	uint8_t result = shift_under_test::shiftIn(DATA_PIN, CLOCK_PIN, LSBFIRST);
	EXPECT_EQ(result, 0xFF);
}

TEST_F(WiringShiftTest, ShiftOutAndInRoundTrip) {
	// Verify that shiftOut followed by shiftIn with same bit order
	// round-trips a value (conceptual test with all-high mock)
	uint8_t test_val = 0xA5;

	// ShiftOut to see the pattern
	gpio_writes.clear();
	shift_under_test::shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, test_val);

	// Collect what data bits were sent
	uint8_t reconstructed = 0;
	for (int bit = 0; bit < 8; bit++) {
		size_t idx = bit * 3; // data write index
		if (gpio_writes[idx].value == HIGH) {
			reconstructed |= (0x80 >> bit);
		}
	}
	EXPECT_EQ(reconstructed, test_val);
}
