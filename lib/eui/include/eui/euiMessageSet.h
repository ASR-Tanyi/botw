#pragma once

#include <message/seadMessageSet.h>
#include "eui/euiMessageString.h"

namespace eui {

class MessageSet : public sead::MessageSet<char16> {
public:
    MessageSet();
    ~MessageSet() override = default;

    /// @return an empty message if there is no message with that label.
    MessageString findMessage(const char* label) const;
    MessageString tryFindMessage(const char* label) const;
    bool hasMessage(const char* label) const;
};

}  // namespace eui
