#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class RagdollSmallDamageIdxChanger : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(RagdollSmallDamageIdxChanger, ksys::act::ai::Behavior)
public:
    explicit RagdollSmallDamageIdxChanger(const InitArg& arg);
    ~RagdollSmallDamageIdxChanger() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const bool* mIsChinkCheck_s{};
    sead::SafeString mKeyName_s{};
    s32 _40 = -1;
    bool _44{};
};
KSYS_CHECK_SIZE_NX150(RagdollSmallDamageIdxChanger, 0x48);

}  // namespace uking::behavior
