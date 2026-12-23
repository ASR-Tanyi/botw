#pragma once

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class TeleportBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(TeleportBase, ksys::act::ai::Action)
public:
    explicit TeleportBase(const InitArg& arg);
    ~TeleportBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual const sead::Vector3f& getTargetPos() const { return getTargetPosParam(); }
    virtual const sead::Vector3f& getTeleportPos() const;
    virtual const sead::Vector3f& getLookAtPos() const { return getTargetPosParam(); }
    virtual s32 getWaitTimeRand() const { return *mWaitTime_s; }
    virtual void updateTeleportPos() {}
    virtual void onTeleportEnd();
    virtual void faceDir(const sead::Vector3f& dir);
    virtual bool findValidPos(const sead::Vector3f& pos, sead::Vector3f* out);
    const sead::Vector3f& getTargetPosParam() const;

    // static_param at offset 0x20
    const int* mWaitTime_s{};
    // static_param at offset 0x28
    const int* mTimeRand_s{};
    // static_param at offset 0x30
    const bool* mIsUseChangePos_s{};
    // static_param at offset 0x38
    const bool* mIsLifeGageKeep_s{};
    // static_param at offset 0x40
    sead::SafeString mEffectName_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    ksys::Timer mTimer{0, 0};
    act::ActorPhysicsStateMaybe mPhysicsState;
    s32 mState = 0;
};

}  // namespace uking::action
