#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Action/actionSiteBossThrowParts.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SiteBossSwordThrowElectricBall : public SiteBossThrowParts {
    SEAD_RTTI_OVERRIDE(SiteBossSwordThrowElectricBall, SiteBossThrowParts)
public:
    explicit SiteBossSwordThrowElectricBall(const InitArg& arg);
    ~SiteBossSwordThrowElectricBall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0xc8
    const float* mMoveSpeed_s{};
    // static_param at offset 0xd0
    const sead::Vector3f* mMoveOffset_s{};
    sead::Vector3f _d8;
    s32 _e4 = 0;
    sead::Matrix33f _e8;
    sead::FixedSafeString<32> _110;
    sead::FixedSafeString<32> _148;
    sead::FixedSafeString<32> _180;
};

}  // namespace uking::action
