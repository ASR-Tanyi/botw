#pragma once

#include <basis/seadTypes.h>
#include "aal/aalSpatialSetting.h"

namespace aal {

class SpatialCalculator;

// TODO: incomplete
class SoundSource {
public:
    SpatialSetting& getSpatialSetting() {
        return *reinterpret_cast<SpatialSetting*>(mSpatialSetting);
    }
    SpatialCalculator* getSpatialCalculator() const { return mSpatialCalculator; }

private:
    u8 _0[0x120];
    /* 0x120 */ u8 mSpatialSetting[0x1a0 - 0x120];
    /* 0x1a0 */ SpatialCalculator* mSpatialCalculator;
};

}  // namespace aal
