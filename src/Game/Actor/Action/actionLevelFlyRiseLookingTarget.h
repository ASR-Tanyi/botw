#pragma once

#include "Game/Actor/Action/actionLevelFlyLook.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class LevelFlyRiseLookingTarget : public LevelFlyLook {
    SEAD_RTTI_OVERRIDE(LevelFlyRiseLookingTarget, LevelFlyLook)
public:
    explicit LevelFlyRiseLookingTarget(const InitArg& arg);
    ~LevelFlyRiseLookingTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool isTargetHeightReached(f32 height) const override;
    f32 getTargetHeight() const override { return mStartPos.y + *mHeight_s; }
};

}  // namespace uking::action
