#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace ksys::act {

/// Handles the AI schedule of an NPC.
// TODO: incomplete
class Schedule {
public:
    virtual ~Schedule();

    const sead::SafeString& getQuestName() const { return mQuestName; }

private:
    void* _8;
    sead::FixedSafeString<64> mQuestName;
};

}  // namespace ksys::act
