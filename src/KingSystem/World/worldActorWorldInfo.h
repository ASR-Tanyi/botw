#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Chemical/chmEnvInfo.h"
#include "KingSystem/System/VFRValue.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RayCastForRequest;
}

namespace ksys::world {

/// Keeps track of the temperature, the wind and the weather at the position of an actor.
class ActorWorldInfo : public sead::hostio::Node {
public:
    ActorWorldInfo();
    virtual ~ActorWorldInfo();

    void reset();
    void releaseRayCast();
    void calc();
    // 0x00000071010f2248
    void update();
    const f32& getWindSpeed() const;

    void setPos(const sead::Vector3f& pos, f32 radius) {
        mPos = pos;
        mRadius = radius;
    }
    void setFlag10() { mFlags.set(0x10); }
    void setFlag20() { mFlags.set(0x20); }

    chm::EnvInfo& getEnvInfo() { return mEnvInfo; }
    const chm::EnvInfo& getEnvInfo() const { return mEnvInfo; }

private:
    /* 0x08 */ sead::BitFlag16 mFlags;
    /* 0x0a */ sead::BitFlag8 _a;
    /* 0x10 */ chm::EnvInfo mEnvInfo;
    /* 0x38 */ phys::RayCastForRequest* mRayCast = nullptr;
    /* 0x40 */ f32 mWindSpeed;
    /* 0x44 */ sead::Vector3f mWindDirection;
    /* 0x50 */ VFRValue mBaseTemperature;
    /* 0x5c */ sead::Vector3f mPos;
    /* 0x68 */ f32 mRadius = 0.0f;
    /* 0x6c */ f32 mTemperatureDay;
    /* 0x70 */ f32 mTemperatureNight;
    /* 0x74 */ f32 mTemperature;
    /* 0x78 */ u8 mNumRayCastFrames = 0;
    /* 0x79 */ u8 _79;
    /* 0x7a */ bool mShouldReset;
    /* 0x7b */ bool _7b;
};
KSYS_CHECK_SIZE_NX150(ActorWorldInfo, 0x80);

}  // namespace ksys::world
