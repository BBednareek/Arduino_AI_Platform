//
// Created by Mini on 29/12/2026.
//

#ifndef ARDUINO_AI_PLATFORM_CONFIG_CHECK_H
#define ARDUINO_AI_PLATFORM_CONFIG_CHECK_H
#include "constants.h"

//TEST 01 - Pin assignment
static_assert(YELLOW_DIODE == 11, "Yellow diode pin assignment is wrong");
static_assert(GREEN_DIODE == 12, "Green diode pin assignment is wrong");
static_assert(RED_DIODE == 13, "Red diode pin assignment is wrong");

//TEST 02 - Pin uniqueness
static_assert(YELLOW_DIODE != GREEN_DIODE, "Yellow diode pin assignment is the same as green one");
static_assert(YELLOW_DIODE != RED_DIODE, "Yellow diode pin assignment is the same as red one");
static_assert(RED_DIODE != GREEN_DIODE, "Red diode pin assignment is the same as green one");

//TEST 03 - Pin range
static_assert(YELLOW_DIODE >= 0 && YELLOW_DIODE <= 13, "Yellow Diode pin range failure");
static_assert(RED_DIODE >= 0 && RED_DIODE <= 13, "Red diode pin range failure");
static_assert(GREEN_DIODE >= 0 && GREEN_DIODE <= 13, "Green diode pin range failure");

//Test 04 - Delay validation
static_assert(DELAY_DURATION_MS >= MIN_DELAY_MS, "Delay duration is too short");
static_assert(DELAY_DURATION_MS <= MAX_DELAY_MS, "Delay duration is too long");
static_assert(MIN_DELAY_MS <= MAX_DELAY_MS, "Invalid min/max delay bounds");

#endif //ARDUINO_AI_PLATFORM_CONFIG_CHECK_H