#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"

namespace uking::behavior {

class SetLocalBoneOffsetRandom : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetLocalBoneOffsetRandom, ksys::act::ai::Behavior)
public:
    explicit SetLocalBoneOffsetRandom(const InitArg& arg);
    ~SetLocalBoneOffsetRandom() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    sead::SafeString mBoneName_s{};
    const sead::Vector3f* mTransOffsetMax_s{};
    const sead::Vector3f* mTransOffsetMin_s{};
    const sead::Vector3f* mRotOffsetMax_s{};
    const sead::Vector3f* mRotOffsetMin_s{};
    ksys::act::BoneHandle mBoneHandle;
};
KSYS_CHECK_SIZE_NX150(SetLocalBoneOffsetRandom, 0x100);

}  // namespace uking::behavior
