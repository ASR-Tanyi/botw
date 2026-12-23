#pragma once

#include "Game/Actor/Behavior/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"

namespace uking::behavior {

class SetNoReactionDCCallBack : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetNoReactionDCCallBack, SetDamageCallback)
public:
    explicit SetNoReactionDCCallBack(const InitArg& arg);
    ~SetNoReactionDCCallBack() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    ksys::act::DamageCallback* getDamageCallback() override { return &mDamageCallback; }

protected:
    uking::act::NoReactionDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetNoReactionDCCallBack, 0x58);

}  // namespace uking::behavior
