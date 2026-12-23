#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GiantWeaponGrabAS : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GiantWeaponGrabAS, ksys::act::ai::Behavior)
public:
    explicit GiantWeaponGrabAS(const InitArg& arg);
    ~GiantWeaponGrabAS() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void changeGrabASOnSlots();
    void changeASKeepFrame();
    void leave() override;
    void loadParams() override;

protected:
    const s32* mTargetBone_s{};
    const s32* mWeaponIdx_s{};
    const s32* mLeftTargetBone_s{};
    const f32* mVeryThinFrame_s{};
    const f32* mThinFrame_s{};
    const f32* mNormalFrame_s{};
    const f32* mThickFrame_s{};
    sead::SafeString mASName_s{};
    sead::SafeString mPartialBone0_s{};
    sead::SafeString mPartialBone1_s{};
    sead::SafeString mPartialBone2_s{};
    sead::SafeString mLeftPartialBone0_s{};
    sead::SafeString mLeftPartialBone1_s{};
    sead::SafeString mLeftPartialBone2_s{};
    void* mGiantPartBoneUnit_a{};
    bool _d8 = false;
    bool _d9 = false;
    void* _e0 = nullptr;
};
KSYS_CHECK_SIZE_NX150(GiantWeaponGrabAS, 0xe8);

}  // namespace uking::behavior
