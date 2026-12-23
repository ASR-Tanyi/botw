#pragma once

#include <gsys/gsysModelAccessKey.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AnimalNeckRotate : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AnimalNeckRotate, ksys::act::ai::Behavior)
public:
    explicit AnimalNeckRotate(const InitArg& arg);
    ~AnimalNeckRotate() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mLimitAngleLR_s{};
    const f32* mRotRate_s{};
    const f32* mResetRotRate_s{};
    const bool* mIsUseParentRotOffset_s{};
    gsys::BoneAccessKeyEx mBoneAccessKey;
};
KSYS_CHECK_SIZE_NX150(AnimalNeckRotate, 0x80);

}  // namespace uking::behavior
