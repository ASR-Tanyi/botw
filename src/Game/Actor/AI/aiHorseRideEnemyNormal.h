#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorseRideEnemyNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(HorseRideEnemyNormal, EnemyNormal)
public:
    explicit HorseRideEnemyNormal(const InitArg& arg);
    ~HorseRideEnemyNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    void resetAwarenessRange() override;
    void enlargeAwarenessRange() override;
    void getNoticeResponse(NoticeResponse* response, s32 idx) override;
    void getNoticeResponseOnChildEnd(NoticeResponse* response, s32 idx) override;

    // static_param at offset 0x3d0
    const float* mSightAwarenessScale_s{};
};

}  // namespace uking::ai
