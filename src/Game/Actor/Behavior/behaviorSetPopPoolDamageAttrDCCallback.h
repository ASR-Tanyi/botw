#pragma once

#include "Game/Actor/Behavior/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"

namespace uking::behavior {

class SetPopPoolDamageAttrDCCallback : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetPopPoolDamageAttrDCCallback, SetDamageCallback)
public:
    explicit SetPopPoolDamageAttrDCCallback(const InitArg& arg);
    ~SetPopPoolDamageAttrDCCallback() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    ksys::act::DamageCallback* getDamageCallback() override { return &mDamageCallback; }

protected:
    const s32* mAttrForSmall_s{};
    const s32* mAttrForFinish_s{};
    uking::act::PopPoolDamageAttrDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetPopPoolDamageAttrDCCallback, 0x70);

}  // namespace uking::behavior
