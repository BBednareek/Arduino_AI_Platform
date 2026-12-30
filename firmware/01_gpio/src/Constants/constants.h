#ifndef ARDUINO_AI_PLATFORM_CONSTANTS_H
#define ARDUINO_AI_PLATFORM_CONSTANTS_H
#include <Arduino.h>

constexpr unsigned long MIN_DELAY_MS      = 10;
constexpr unsigned long MAX_DELAY_MS      = 10000;
constexpr unsigned long DELAY_DURATION_MS = 1000;

constexpr pin_size_t YELLOW_DIODE  = 8;
constexpr pin_size_t GREEN_DIODE   = 12;
constexpr pin_size_t RED_DIODE     = 13;

constexpr uint16_t TICK_DURATION_MS = 50;

constexpr uint16_t RED_HALF_PERIOD_MS    = 100;
constexpr uint16_t YELLOW_HALF_PERIOD_MS = 250;
constexpr uint16_t GREEN_HALF_PERIOD_MS  = 500;

constexpr uint16_t RED_HALF_PERIOD_TICKS    {RED_HALF_PERIOD_MS/TICK_DURATION_MS};
constexpr uint16_t YELLOW_HALF_PERIOD_TICKS {YELLOW_HALF_PERIOD_MS/TICK_DURATION_MS};
constexpr uint16_t GREEN_HALF_PERIOD_TICKS  {GREEN_HALF_PERIOD_MS/TICK_DURATION_MS};

#endif //ARDUINO_AI_PLATFORM_CONSTANTS_H