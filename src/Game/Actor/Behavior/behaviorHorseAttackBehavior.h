#pragma once

#include <gsys/gsysModelAccessKey.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class HorseAttackBehavior : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(HorseAttackBehavior, ksys::act::ai::Behavior)
public:
    explicit HorseAttackBehavior(const InitArg& arg);
    ~HorseAttackBehavior() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mChargeAttackOffsetY_s{};
    const bool* mIsRemovedAllAtkCollision_s{};
    sead::SafeString mAtkCollisionName_s{};
    gsys::BoneAccessKeyEx mBoneAccessKey1;
    gsys::BoneAccessKeyEx mBoneAccessKey2;
    gsys::BoneAccessKeyEx mBoneAccessKey3;
    gsys::BoneAccessKeyEx mBoneAccessKey4;
    s32 _128 = 0;
};
KSYS_CHECK_SIZE_NX150(HorseAttackBehavior, 0x130);

}  // namespace uking::behavior
