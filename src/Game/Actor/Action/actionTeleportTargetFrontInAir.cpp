#include "Game/Actor/Action/actionTeleportTargetFrontInAir.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

TeleportTargetFrontInAir::TeleportTargetFrontInAir(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

TeleportTargetFrontInAir::~TeleportTargetFrontInAir() = default;

bool TeleportTargetFrontInAir::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void TeleportTargetFrontInAir::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    act::disableActorPhysicsAndTargeting(actor, &mPhysicsState, false, false);
    if (auto* x = actor->get598())
        x->_26.set(1);
    mState = 0;
    _60 = sead::Vector3f::zero;
    if (!actor->getCharacterController() && !actor->getMainBody()) {
        mState = 4;
        setFailed();
    }
}

void TeleportTargetFrontInAir::leave_() {
    act::restoreActorPhysicsAndTargeting(mActor, &mPhysicsState, false);
    if (auto* x = mActor->get598())
        x->_26.reset(1);
}

void TeleportTargetFrontInAir::loadParams_() {
    getStaticParam(&mDistMin_s, "DistMin");
    getStaticParam(&mDistMax_s, "DistMax");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getStaticParam(&mTerritoryArea_s, "TerritoryArea");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
}

void TeleportTargetFrontInAir::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
