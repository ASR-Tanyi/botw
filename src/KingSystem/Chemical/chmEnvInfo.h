#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

/// Describes the environment of a chemical object.
struct EnvInfo {
    EnvInfo();
    virtual ~EnvInfo();

    void copyFrom(const EnvInfo& other) {
        flags = other.flags;
        temperature = other.temperature;
        rain_ratio_maybe = other.rain_ratio_maybe;
        wind_speed = other.wind_speed;
        wind_direction = other.wind_direction;
        fire_level = other.fire_level;
    }

    f32 getTemperature() const {
        const bool limited = flags.isOnAll(0x41);
        const f32 value = temperature;
        return limited && value > 39.0f ? 39.0f : value;
    }

    /* 0x08 */ sead::BitFlag32 flags;
    /* 0x0c */ f32 temperature = 30.0f;
    /* 0x10 */ f32 rain_ratio_maybe = 0.0f;
    /* 0x14 */ f32 wind_speed = 0.0f;
    /* 0x18 */ sead::Vector3f wind_direction = sead::Vector3f::ex;
    /* 0x24 */ u8 fire_level = 0;
};
KSYS_CHECK_SIZE_NX150(EnvInfo, 0x28);

}  // namespace ksys::chm
