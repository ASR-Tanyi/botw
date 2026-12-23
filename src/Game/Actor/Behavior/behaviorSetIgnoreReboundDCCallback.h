#pragma once

#include "Game/Actor/Damage/actDamageCallbacks.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetIgnoreReboundDCCallback : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetIgnoreReboundDCCallback, ksys::act::ai::Behavior)
public:
    explicit SetIgnoreReboundDCCallback(const InitArg& arg);
    ~SetIgnoreReboundDCCallback() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const bool* mEnableRebound_s{};
    const bool* mEnableReboundStrong_s{};
    const bool* mEnableReboundSuper_s{};
    uking::act::IgnoreReboundDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetIgnoreReboundDCCallback, 0x68);

}  // namespace uking::behavior
