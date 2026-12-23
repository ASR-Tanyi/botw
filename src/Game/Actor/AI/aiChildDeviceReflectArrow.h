#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiWithoutWeaponArrow.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class ChildDeviceReflectArrow : public WithoutWeaponArrow {
    SEAD_RTTI_OVERRIDE(ChildDeviceReflectArrow, WithoutWeaponArrow)
public:
    explicit ChildDeviceReflectArrow(const InitArg& arg);
    ~ChildDeviceReflectArrow() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    // static_param at offset 0x140
    const int* mReflectCountMax_s{};
    // static_param at offset 0x148
    const float* mReflectAimSpeed_s{};
    // static_param at offset 0x150
    const float* mReflectAccel_s{};
    bool mIsReflectRequested = false;
    bool _159 = false;
    bool _15a = false;
    s32 mReflectCount = 0;
    sead::Vector3f _160{0, 0, 0};
    f32 _16c;
    f32 _170;
    sead::Vector3f mTargetPos;
    ksys::Timer _180;
};

}  // namespace uking::ai
