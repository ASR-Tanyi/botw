#pragma once

#include "Game/Actor/Behavior/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"
#include "Game/Actor/Damage/actTgtHitFilter.h"

namespace uking::behavior {

class SetThroughArrow : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetThroughArrow, SetDamageCallback)
public:
    explicit SetThroughArrow(const InitArg& arg);
    ~SetThroughArrow() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    ksys::act::DamageCallback* getDamageCallback() override { return &mDamageCallback; }

protected:
    class HitFilter : public uking::act::TgtHitFilter {
        bool shouldIgnoreHit(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6,
                             const HitInfoMaybe& info) override;
    };

    uking::act::ThroughArrowDamageCallback mDamageCallback;
    HitFilter mHitFilter;
};
KSYS_CHECK_SIZE_NX150(SetThroughArrow, 0x80);

}  // namespace uking::behavior
