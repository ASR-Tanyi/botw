#include "Game/Actor/Action/actionGuardianMiniBeamMove.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

GuardianMiniBeamMove::GuardianMiniBeamMove(const InitArg& arg) : BeamMove(arg) {}

GuardianMiniBeamMove::~GuardianMiniBeamMove() = default;

void GuardianMiniBeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    BeamMove::enter_(params);
    _98 = 0;
    if (auto* body = mActor->getMainBody())
        body->setGravityFactor(0.0f);
    ksys::xlink::xlinkSearchAndEmit(mActor, "Beam", ksys::xlink::LinkType::Both, &mXLinkHandles);
}

void GuardianMiniBeamMove::leave_() {
    BeamMove::leave_();
}

void GuardianMiniBeamMove::loadParams_() {
    BeamMove::loadParams_();
    getStaticParam(&mReboundDeccel_s, "ReboundDeccel");
}

void GuardianMiniBeamMove::calc_() {
    BeamMove::calc_();
}

s32 GuardianMiniBeamMove::getAttackAttr() {
    return 1;
}

f32 GuardianMiniBeamMove::getReflectSpeedScale() {
    return *mReboundDeccel_s;
}

}  // namespace uking::action
