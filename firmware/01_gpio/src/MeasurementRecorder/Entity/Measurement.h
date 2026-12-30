#ifndef ARDUINO_AI_PLATFORM_MEASUREMENT_H
#define ARDUINO_AI_PLATFORM_MEASUREMENT_H

#include <cstdint>

struct Measurement {
    std::uint32_t timestampUs = 0;
    std::uint8_t pinNumber = 0;
    bool state = false;
};

#endif //ARDUINO_AI_PLATFORM_MEASUREMENT_H