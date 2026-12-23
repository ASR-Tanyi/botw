#include "Game/Actor/Action/actionSlippedBackWalkBase.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

SlippedBackWalkBase::SlippedBackWalkBase(const InitArg& arg) : BackWalkBase(arg) {}

SlippedBackWalkBase::~SlippedBackWalkBase() = default;

bool SlippedBackWalkBase::init_(sead::Heap* heap) {
    return BackWalkBase::init_(heap);
}

void SlippedBackWalkBase::enter_(ksys::act::ai::InlineParamPack* params) {
    BackWalkBase::enter_(params);
}

void SlippedBackWalkBase::leave_() {
    BackWalkBase::leave_();
}

void SlippedBackWalkBase::loadParams_() {
    BackWalkBase::loadParams_();
    getStaticParam(&mAccRatio_s, "AccRatio");
}

void SlippedBackWalkBase::calc_() {
    BackWalkBase::calc_();
}

void SlippedBackWalkBase::updateMoveWhileTurning(ksys::phys::CharacterController* controller) {
    auto* actor = mActor;
    sead::Vector3f front;
    actor->getMtx().getBase(front, 2);
    front.normalize();
    const sead::Vector3f dir = front;
    ai::turnCharacterControllerTowardDir(controller, actor, -dir * (*mDecelRatio_s * *mSpeed_s),
                                         0.1f);
}

void SlippedBackWalkBase::updateMove(ksys::phys::CharacterController* controller) {
    auto* actor = mActor;
    sead::Vector3f front;
    actor->getMtx().getBase(front, 2);
    front.normalize();
    const sead::Vector3f dir = front;
    ai::turnCharacterControllerTowardDir(controller, actor, -dir * *mSpeed_s, 0.1f);
}

}  // namespace uking::action
