#pragma once

#include "Game/Actor/Damage/actTgtHitFilter.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetThroughCloseWeapon : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetThroughCloseWeapon, ksys::act::ai::Behavior)
public:
    explicit SetThroughCloseWeapon(const InitArg& arg);
    ~SetThroughCloseWeapon() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    class HitFilter : public uking::act::TgtHitFilter {
        bool shouldIgnoreHit(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6,
                             const HitInfoMaybe& info) override;
    };

    HitFilter mHitFilter;
};
KSYS_CHECK_SIZE_NX150(SetThroughCloseWeapon, 0x50);

}  // namespace uking::behavior
