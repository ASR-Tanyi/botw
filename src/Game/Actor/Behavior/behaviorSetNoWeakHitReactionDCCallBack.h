#pragma once

#include "Game/Actor/Behavior/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"

namespace uking::behavior {

class SetNoWeakHitReactionDCCallBack : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetNoWeakHitReactionDCCallBack, SetDamageCallback)
public:
    explicit SetNoWeakHitReactionDCCallBack(const InitArg& arg);
    ~SetNoWeakHitReactionDCCallBack() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    ksys::act::DamageCallback* getDamageCallback() override { return &mDamageCallback; }

protected:
    uking::act::NoWeakHitReactionDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetNoWeakHitReactionDCCallBack, 0x58);

}  // namespace uking::behavior
