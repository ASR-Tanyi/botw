#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::behavior {

class NeckRotateToPlayerAndNPC : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(NeckRotateToPlayerAndNPC, ksys::act::ai::Behavior)
public:
    explicit NeckRotateToPlayerAndNPC(const InitArg& arg);
    ~NeckRotateToPlayerAndNPC() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void findPlayerOrNpcInViewCone();
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mUpdateInterval_s{};
    const f32* mLimitDistance_s{};
    const f32* mLimitAngle_s{};
    const bool* mIsUseAwnSight_s{};
    ksys::act::BaseProcLink mTarget;
    ksys::Timer mUpdateTimer;
};
KSYS_CHECK_SIZE_NX150(NeckRotateToPlayerAndNPC, 0x68);

}  // namespace uking::behavior
