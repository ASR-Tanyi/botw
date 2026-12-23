#pragma once

#include <prim/seadDelegate.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::behavior {

class CastleBarrierCollisionSpecify : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(CastleBarrierCollisionSpecify, ksys::act::ai::Behavior)
public:
    explicit CastleBarrierCollisionSpecify(const InitArg& arg);

    void setUpColBody(ksys::phys::RigidBody* body);
    bool init_(sead::Heap* heap) override;
    void enter() override;
    void leave() override;

protected:
    sead::Delegate1<CastleBarrierCollisionSpecify, ksys::phys::RigidBody*> mColBodySetup{
        this, &CastleBarrierCollisionSpecify::setUpColBody};
};
KSYS_CHECK_SIZE_NX150(CastleBarrierCollisionSpecify, 0x48);

}  // namespace uking::behavior
