#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class LynelGearAttackCollision : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(LynelGearAttackCollision, ksys::act::ai::Behavior)
public:
    explicit LynelGearAttackCollision(const InitArg& arg);
    ~LynelGearAttackCollision() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void activateAttackSensorForIndex(s32 idx);
    void leave() override;
    void loadParams() override;

protected:
    const s32* mAttackIntensity_s{};
    const f32* mDamageScaleGear0_s{};
    const f32* mDamageScaleGear1_s{};
    const f32* mDamageScaleGear2_s{};
    const f32* mDamageScaleGear3_s{};
    const f32* mDamageScaleGearTop_s{};
    const bool* mIsGuardPierce_s{};
    const bool* mIsForceGuardBreak_s{};
    const bool* mIsIniviciblePierce_s{};
    sead::SafeString mAttackRigidName_s{};
    f32 _80 = 0.0f;
    f32 _84 = 0.0f;
    f32 _88 = 0.0f;
    s32 _8c = 0;
    bool _90 = false;
};
KSYS_CHECK_SIZE_NX150(LynelGearAttackCollision, 0x98);

}  // namespace uking::behavior
