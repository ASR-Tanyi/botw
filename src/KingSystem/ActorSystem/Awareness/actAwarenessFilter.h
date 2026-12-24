#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class AwarenessInstance;
class AwarenessSourceBase;

/// Used to iterate over detected awareness sources.
/// See DetectedAwarenessSources::findNext.
class AwarenessFilter {
public:
    AwarenessFilter() = default;
    virtual ~AwarenessFilter();

    virtual bool isMatch(AwarenessSourceBase* source) = 0;

    /// Index of the source that was found last.
    /* 0x08 */ s32 mIndex = -1;
    /* 0x10 */ AwarenessFilter* mPrev = nullptr;
    /* 0x18 */ AwarenessFilter* mNext = nullptr;
    /* 0x20 */ AwarenessInstance* mInstance = nullptr;
};
KSYS_CHECK_SIZE_NX150(AwarenessFilter, 0x28);

}  // namespace ksys::act
