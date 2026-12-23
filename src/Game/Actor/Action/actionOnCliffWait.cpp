#include "Game/Actor/Action/actionOnCliffWait.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

OnCliffWait::OnCliffWait(const InitArg& arg) : ksys::act::ai::Action(arg) {}

OnCliffWait::~OnCliffWait() = default;

bool OnCliffWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OnCliffWait::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    if (auto* controller = mActor->getCharacterController()) {
        mPrevState = controller->getState();
        controller->sub_7100F5F458(ksys::phys::CharacterState::Climbing);
    }
    mFlags.set(Flag::Changeable);
}

void OnCliffWait::leave_() {
    if (auto* controller = mActor->getCharacterController())
        controller->sub_7100F5F458(mPrevState);
}

void OnCliffWait::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

void OnCliffWait::calc_() {
    auto* actor = mActor;
    if (auto* controller = actor->getCharacterController()) {
        act::dampCharacterControllerLinearVelocity(controller, *mPosReduceRatio_s);
        act::dampCharacterControllerAngularVelocity(controller, *mAngReduceRatio_s);
    } else if (auto* body = actor->getMainBody()) {
        act::dampRigidBodyLinearVelocity(body, *mPosReduceRatio_s);
        act::dampRigidBodyAngularVelocity(body, *mAngReduceRatio_s);
    }
}

}  // namespace uking::action
