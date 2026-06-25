/*
 * Copyright (c) Arduino s.r.l. and/or its affiliated companies
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file zephyrInstanceMacros.h
 * @brief Shared macros for declaring peripheral instances from devicetree.
 *
 * SPI, Wire (I2C), and CAN libraries share the same pattern for declaring
 * global objects driven by the zephyr,user devicetree node. This header
 * provides generic callback macros used with DT_FOREACH_PROP_ELEM_VARGS
 * to eliminate per-library boilerplate.
 *
 * Usage (in a .cpp file):
 *
 *   #define _ZARD_INST_DEFINED_0 1
 *   DT_FOREACH_PROP_ELEM_VARGS(DT_PATH(zephyr_user), spis,
 *       ZARD_DT_INST_DEFINE, arduino::ZephyrSPI, SPI)
 *   #undef _ZARD_INST_DEFINED_0
 *
 * Usage (in a .h file for extern declarations):
 *
 *   #define _ZARD_INST_DEFINED_0 1
 *   DT_FOREACH_PROP_ELEM_VARGS(DT_PATH(zephyr_user), spis,
 *       ZARD_DT_INST_EXTERN, arduino::ZephyrSPI, SPI)
 *   #undef _ZARD_INST_DEFINED_0
 */

#pragma once

#include <zephyr/devicetree.h>
#include <zephyr/sys/util_macro.h>

/**
 * ZARD_DT_INST_DEFINE - DT_FOREACH_PROP_ELEM_VARGS callback for definitions.
 *
 * For index 0: expands to `type name(DEVICE_DT_GET(...));`
 * For index N: expands to `type name##N(DEVICE_DT_GET(...));`
 */
#define ZARD_DT_INST_DEFINE(n, p, i, type, name)                                                   \
	COND_CODE_1(_ZARD_INST_DEFINED_##i,                                                            \
		(type name(DEVICE_DT_GET(DT_PHANDLE_BY_IDX(n, p, i)));),                                   \
		(type name##i(DEVICE_DT_GET(DT_PHANDLE_BY_IDX(n, p, i)));))

/**
 * ZARD_DT_INST_EXTERN - DT_FOREACH_PROP_ELEM_VARGS callback for extern decls.
 *
 * For index 0: expands to `extern type name;`
 * For index N: expands to `extern type name##N;`
 */
#define ZARD_DT_INST_EXTERN(n, p, i, type, name)                                                   \
	COND_CODE_1(_ZARD_INST_DEFINED_##i,                                                            \
		(extern type name;),                                                                       \
		(extern type name##i;))

