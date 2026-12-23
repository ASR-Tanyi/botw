#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class FlyingCharacterFreeFallBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(FlyingCharacterFreeFallBase, ksys::act::ai::Action)
public:
    explicit FlyingCharacterFreeFallBase(const InitArg& arg);
    ~FlyingCharacterFreeFallBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void onFallStart();
    virtual void playFallAS();
    virtual void calcInAir(ksys::phys::CharacterController* controller);
    virtual void onLand();
    virtual void playOnGroundAS();
    virtual void calcOnGround(ksys::phys::CharacterController* controller);
    virtual bool isOnGround();

    // static_param at offset 0x20
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x28
    const float* mRotReduceRatio_s{};
    // static_param at offset 0x30
    const bool* mIsControlRotation_s{};
    // static_param at offset 0x38
    const bool* mIsSetBackLastState_s{};
    sead::Matrix33f mRotMtx;
    bool mIsOnGround{};
    ksys::act::CCAccessor mCCAccessor;
};

}  // namespace uking::action
