#pragma once

#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::act {
class SensorAttackInfo;
}  // namespace uking::act

namespace uking::behavior {

struct ImpulseInfoMaybe {
    sead::Vector3f impulse;
    u8 _c[0x18 - 0xc];
    uking::act::SensorAttackInfo* attack_info;
};

class SetReceivedImpulseRate : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetReceivedImpulseRate, ksys::act::ai::Behavior)
public:
    explicit SetReceivedImpulseRate(const InitArg& arg);
    ~SetReceivedImpulseRate() override;

    void scaleImpulse(ImpulseInfoMaybe* info);
    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mImpulseRate_s{};
    sead::Delegate1<SetReceivedImpulseRate, ImpulseInfoMaybe*> mImpulseCallback{
        this, &SetReceivedImpulseRate::scaleImpulse};
};
KSYS_CHECK_SIZE_NX150(SetReceivedImpulseRate, 0x50);

}  // namespace uking::behavior
