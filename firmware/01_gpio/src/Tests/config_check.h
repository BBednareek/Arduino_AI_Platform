#ifndef ARDUINO_AI_PLATFORM_CONFIG_CHECK_H
#define ARDUINO_AI_PLATFORM_CONFIG_CHECK_H
#include "../Constants/constants.h"

//TEST 01 - Pin assignment
static_assert(YELLOW_DIODE == 8, "Yellow diode pin assignment is wrong");
static_assert(GREEN_DIODE == 12, "Green diode pin assignment is wrong");
static_assert(RED_DIODE == 13, "Red diode pin assignment is wrong");

//TEST 02 - Pin uniqueness
static_assert(YELLOW_DIODE != GREEN_DIODE, "Yellow diode pin assignment is the same as green one");
static_assert(YELLOW_DIODE != RED_DIODE, "Yellow diode pin assignment is the same as red one");
static_assert(RED_DIODE != GREEN_DIODE, "Red diode pin assignment is the same as green one");

//TEST 03 - Pin range
static_assert(YELLOW_DIODE <= 13, "Yellow Diode pin range failure");
static_assert(RED_DIODE <= 13, "Red diode pin range failure");
static_assert(GREEN_DIODE <= 13, "Green diode pin range failure");

//Test 04 - Delay validation
static_assert(TICK_DURATION_MS > 0, "Tick duration must be greater than zero");

//Test 06 - half-period validation
static_assert(RED_HALF_PERIOD_MS >= TICK_DURATION_MS, "Red half period must be greater or equal tick duration");
static_assert(YELLOW_HALF_PERIOD_MS >= TICK_DURATION_MS, "Yellow half period must be greater or equal tick duration");
static_assert(GREEN_HALF_PERIOD_MS >= TICK_DURATION_MS, "Green half period must be greater or equal tick duration");

//Test 07 - Tick divisibility

static_assert(RED_HALF_PERIOD_MS % TICK_DURATION_MS == 0, "Red half period ms must be divisible by tick duration");
static_assert(YELLOW_HALF_PERIOD_MS % TICK_DURATION_MS == 0, "Yellow half period ms must be divisible by tick duration");
static_assert(GREEN_HALF_PERIOD_MS % TICK_DURATION_MS == 0, "Green half period ms must be divisible by tick duration");

//Test 08 - Tick count range
static_assert(GREEN_HALF_PERIOD_TICKS > 0 && GREEN_HALF_PERIOD_TICKS <= UINT8_MAX, "Green half period ticks must be 1 <= Ticks <= UINT8_MAX");
static_assert(RED_HALF_PERIOD_TICKS > 0 && RED_HALF_PERIOD_TICKS <= UINT8_MAX, "Red half period ticks must be 1 <= Ticks <= UINT8_MAX");
static_assert(YELLOW_HALF_PERIOD_TICKS > 0 && YELLOW_HALF_PERIOD_TICKS <= UINT8_MAX, "Yellow half period ticks must be 1 <= Ticks <= UINT8_MAX");

//Test 09 - Experiment lifetime
static_assert(EXPERIMENT_DURATION_MS > 0, "Experiment duration must be greater than zero");
static_assert(EXPERIMENT_DURATION_MS % TICK_DURATION_MS == 0, "Experiment duration must be divisible by tick duration");
static_assert(EXPERIMENT_TICKS/RED_HALF_PERIOD_TICKS + EXPERIMENT_TICKS/YELLOW_HALF_PERIOD_TICKS + EXPERIMENT_TICKS/GREEN_HALF_PERIOD_TICKS < bufferCapacity);
#endif //ARDUINO_AI_PLATFORM_CONFIG_CHECK_H