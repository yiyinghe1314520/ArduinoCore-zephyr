/*
 * Copyright (c) Arduino s.r.l. and/or its affiliated companies
 * Copyright (c) 2022 Dhruva Gole
 * Copyright (c) 2026 TOKITA Hiroshi
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <Arduino.h>
#include <zephyr/logging/log.h>
#include "wiring_private.h"

LOG_MODULE_REGISTER(arduino_digital, CONFIG_LOG_DEFAULT_LEVEL);

using namespace zephyr::arduino;

/*
 *  The ACTIVE_HIGH flag is set so that A low physical
 *  level on the pin will be interpreted as value 0.
 *  A high physical level will be interpreted as value 1
 */
void pinMode(pin_size_t pinNumber, PinMode pinMode) {
	RETURN_ON_INVALID_PIN(pinNumber);
	int ret = 0;

	if (pinMode == INPUT) {
		ret = gpio_pin_configure_dt(&arduino_pins[pinNumber], GPIO_INPUT | GPIO_ACTIVE_HIGH);
	} else if (pinMode == INPUT_PULLUP) {
		ret = gpio_pin_configure_dt(&arduino_pins[pinNumber],
									GPIO_INPUT | GPIO_PULL_UP | GPIO_ACTIVE_HIGH);
	} else if (pinMode == INPUT_PULLDOWN) {
		ret = gpio_pin_configure_dt(&arduino_pins[pinNumber],
									GPIO_INPUT | GPIO_PULL_DOWN | GPIO_ACTIVE_HIGH);
	} else if (pinMode == OUTPUT) {
		ret = gpio_pin_configure_dt(&arduino_pins[pinNumber], GPIO_OUTPUT_LOW | GPIO_ACTIVE_HIGH);
	}

	if (ret < 0) {
		LOG_ERR("gpio_pin_configure_dt failed for pin %u: %d", pinNumber, ret);
	}
}

void digitalWrite(pin_size_t pinNumber, PinStatus status) {
	RETURN_ON_INVALID_PIN(pinNumber);

	int ret = gpio_pin_set_dt(&arduino_pins[pinNumber], status);
	if (ret < 0) {
		LOG_ERR("gpio_pin_set_dt failed for pin %u: %d", pinNumber, ret);
	}
}

PinStatus digitalRead(pin_size_t pinNumber) {
	RETURN_ON_INVALID_PIN(pinNumber, LOW);

	int ret = gpio_pin_get_dt(&arduino_pins[pinNumber]);
	if (ret < 0) {
		LOG_ERR("gpio_pin_get_dt failed for pin %u: %d", pinNumber, ret);
		return LOW;
	}
	return (ret == 1) ? HIGH : LOW;
}
