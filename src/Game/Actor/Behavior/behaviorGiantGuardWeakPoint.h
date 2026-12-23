#pragma once

#include "Game/Actor/actGiantGuardWeakPointPart.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/System/Timer.h"

namespace uking::behavior {

class GiantGuardWeakPoint : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GiantGuardWeakPoint, ksys::act::ai::Behavior)
public:
    explicit GiantGuardWeakPoint(const InitArg& arg);
    ~GiantGuardWeakPoint() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    bool isPlayerCameraAimingAtActor();
    void leave() override;
    void loadParams() override;

protected:
    const s32* mTargetBone_s{};
    const s32* mDelayTime_s{};
    const s32* mWeakPointArmorIdx_s{};
    const f32* mGuardAngleRange_s{};
    const f32* mRestLifeRate_s{};
    sead::SafeString mGuardStartAS_s{};
    sead::SafeString mGuardLoopAS_s{};
    sead::SafeString mGuardEndAS_s{};
    sead::SafeString mGuardTgName_s{};
    sead::SafeString mPartialBoneName_s{};
    void* mGiantPartBoneUnit_a{};
    uking::act::GiantGuardWeakPointPart mPart{mActor};
    ksys::Timer mDelayTimer{0.0f, 0.0f};
    bool _134 = false;
    bool _135 = false;
    void* _138 = nullptr;
};
KSYS_CHECK_SIZE_NX150(GiantGuardWeakPoint, 0x140);

}  // namespace uking::behavior
