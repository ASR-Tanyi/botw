#pragma once

#include "Game/Actor/Behavior/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"

namespace uking::behavior {

class UnderSelectedReactionNoAction : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(UnderSelectedReactionNoAction, SetDamageCallback)
public:
    explicit UnderSelectedReactionNoAction(const InitArg& arg);
    ~UnderSelectedReactionNoAction() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    ksys::act::DamageCallback* getDamageCallback() override { return &mDamageCallback; }

protected:
    const s32* mReactionID_s{};
    uking::act::UnderSelectedReactionNoActionDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(UnderSelectedReactionNoAction, 0x60);

}  // namespace uking::behavior
