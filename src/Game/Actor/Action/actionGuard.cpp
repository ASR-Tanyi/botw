#include "Game/Actor/Action/actionGuard.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

Guard::Guard(const InitArg& arg) : KnockBackHitImpactForce(arg) {}

void Guard::enter_(ksys::act::ai::InlineParamPack* params) {
    KnockBackHitImpactForce::enter_(params);
}

void Guard::playGuardShockAS() {
    playAS("GuardShock", false, 0, 0, -1.0f);
}

void Guard::loadParams_() {
    KnockBackHitImpactForce::loadParams_();
    getStaticParam(&mRotSubsAngRate_s, "RotSubsAngRate");
}

bool Guard::isChangeable() const {
    return true;
}

void Guard::calc_() {
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;
    act::dampCharacterControllerAngularVelocity(controller, 0.8f);
    KnockBackHitImpactForce::calc_();
}

}  // namespace uking::action
