#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Damage/actDamageCallbacks.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyLifted : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyLifted, ksys::act::ai::Ai)
public:
    explicit EnemyLifted(const InitArg& arg);

    bool isFinished() const override {
        return mFlags.isOn(Flag::Finished) ||
               (isCurrentChild("着地") && getCurrentChild()->isFinished());
    }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;
    // 0x0000007100396e8c
    void changeToHurl(const sead::Vector3f& velocity, bool x);

protected:
    virtual void onDroppedMaybe() {}

    sead::Vector3f mVelocityMaybe{0, 0, 0};
    uking::act::EnemyLiftedDamageCallback _48;
};

}  // namespace uking::ai
