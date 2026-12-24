#pragma once

#include <prim/seadDelegate.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::behavior {

class AirWallCollisionSpecify : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AirWallCollisionSpecify, ksys::act::ai::Behavior)
public:
    explicit AirWallCollisionSpecify(const InitArg& arg);

    void setUpColBodyHitEntities(ksys::phys::RigidBody* body);
    void enter() override;
    void calc() override;
    void loadParams() override;
    void setUpColBodyGroundHit2Only(ksys::phys::RigidBody* body);

protected:
    void updateCollisionType();

    sead::Delegate1<AirWallCollisionSpecify, ksys::phys::RigidBody*> mColBodySetup{
        this, &AirWallCollisionSpecify::setUpColBodyHitEntities};
    s32 mCollisionType = 3;
    const s32* mAirWallCollision_m{};
};
KSYS_CHECK_SIZE_NX150(AirWallCollisionSpecify, 0x58);

}  // namespace uking::behavior
