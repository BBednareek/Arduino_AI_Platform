#ifndef ARDUINO_AI_PLATFORM_COMMANDPARSER_H
#define ARDUINO_AI_PLATFORM_COMMANDPARSER_H
#include "CommandResult.h"
#include <array>
#include <cstddef>

class CommandParser {
public:
    [[nodiscard]] CommandResult consume(char next) noexcept;
    void reset() noexcept;

private:
    static constexpr std::size_t CAPACITY_ = 16;
    std::array<char, CAPACITY_> buffer_ = {};
    std::size_t length_ = 0;
    bool overflow_ = false;
};


#endif //ARDUINO_AI_PLATFORM_COMMANDPARSER_H