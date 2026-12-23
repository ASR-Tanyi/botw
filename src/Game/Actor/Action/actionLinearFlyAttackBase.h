#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/Damage/actDamageCallbacks.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class LinearFlyAttackBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LinearFlyAttackBase, ksys::act::ai::Action)
public:
    explicit LinearFlyAttackBase(const InitArg& arg);
    ~LinearFlyAttackBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual u32 getAttackType() const { return 0x2000; }
    virtual void getTargetUpDir(sead::Vector3f* dir) const;
    virtual f32 getUpRotateSpeed() const { return 30.0f; }

    // static_param at offset 0x20
    const int* mTime_s{};
    // static_param at offset 0x28
    const float* mAttackSpeed_s{};
    // static_param at offset 0x30
    const float* mAttackSlowDownRatio_s{};
    // static_param at offset 0x38
    const float* mTargetHeightOffset_s{};
    // static_param at offset 0x40
    const float* mThroughDist_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};
    act::IgnoreSmallHitDamageCallback mDamageCallback;
    sead::Matrix33f mRotMtx;
    ksys::Timer mTimer;
    sead::Vector3f mStartPos;
    f32 mTargetDistance = 0;
    sead::Vector3f mMoveDir;
    ksys::VFRValue mSpeed;
    bool _d0 = false;
};

}  // namespace uking::action
