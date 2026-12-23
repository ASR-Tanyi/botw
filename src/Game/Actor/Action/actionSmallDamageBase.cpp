#include "Game/Actor/Action/actionSmallDamageBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

SmallDamageBase::SmallDamageBase(const InitArg& arg) : KnockBackHitImpactForce(arg) {}

void SmallDamageBase::enter_(ksys::act::ai::InlineParamPack* params) {
    KnockBackHitImpactForce::enter_(params);
}

void SmallDamageBase::calc_() {
    if (auto* controller = mActor->getCharacterController())
        act::dampCharacterControllerAngularVelocity(controller, 0.5f);
    else if (auto* body = mActor->getMainBody())
        act::dampRigidBodyAngularVelocity(body, 0.5f);
    KnockBackHitImpactForce::calc_();
}

}  // namespace uking::action
