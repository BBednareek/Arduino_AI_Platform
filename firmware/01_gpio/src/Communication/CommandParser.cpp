#include "CommandParser.h"
#include <string_view>

void CommandParser::reset() noexcept {
    length_ = 0;
    overflow_ = false;
}

CommandResult CommandParser::consume(const char next) noexcept {
    const std::string_view command = "READ";
    auto result = CommandResult::INCOMPLETE;

    if (next == '\n') {
        if (overflow_) {
            reset();
            return CommandResult::BUFFER_OVERFLOW;
        }

        std::string_view bufferState {buffer_.data(), length_};

        if (!bufferState.empty() && bufferState.back() == '\r')
            bufferState.remove_suffix(1);

        if (bufferState == command) {
            result =  CommandResult::READ;
        } else {
            result = CommandResult::INVALID;
        }

        reset();
        return result;
    }

    if (buffer_.size() <= length_) {
        overflow_ = true;
    } else {
        buffer_[length_] = next;
        length_++;
    }

    return result;
}
