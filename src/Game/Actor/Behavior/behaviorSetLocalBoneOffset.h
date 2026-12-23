#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"

namespace uking::behavior {

class SetLocalBoneOffset : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetLocalBoneOffset, ksys::act::ai::Behavior)
public:
    explicit SetLocalBoneOffset(const InitArg& arg);
    ~SetLocalBoneOffset() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    sead::SafeString mBoneName_s{};
    const sead::Vector3f* mTransOffset_s{};
    const sead::Vector3f* mRotOffset_s{};
    ksys::act::BoneHandle mBoneHandle;
};
KSYS_CHECK_SIZE_NX150(SetLocalBoneOffset, 0xf0);

}  // namespace uking::behavior
