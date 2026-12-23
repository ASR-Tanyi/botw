#pragma once

#include <cmath>
#include <math/seadVector.h>
#include "Game/Actor/Action/actionTeleportBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class LandTeleport : public TeleportBase {
    SEAD_RTTI_OVERRIDE(LandTeleport, TeleportBase)
public:
    explicit LandTeleport(const InitArg& arg);
    ~LandTeleport() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    const sead::Vector3f& getTeleportPos() const override;
    void updateTeleportPos() override;
    void onTeleportEnd() override;
    bool findValidPos(const sead::Vector3f& pos, sead::Vector3f* out) override;
    virtual void calcTeleportOffset();
    virtual bool canTeleportToPos();

    // static_param at offset 0x78
    const float* mDistXZ_s{};
    // static_param at offset 0x80
    const float* mDistY_s{};
    // static_param at offset 0x88
    const float* mSearchClosestPointRadius_s{};
    // static_param at offset 0x90
    const bool* mIsNormalizeAxisY_s{};
    sead::Vector3f mTeleportPos = sead::Vector3f::zero;
    sead::Vector3f mTeleportOffset = sead::Vector3f::zero;
    sead::Vector3f mValidPosMaybe{NAN, NAN, NAN};
};

}  // namespace uking::action
