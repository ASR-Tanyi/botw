#include "Game/Actor/NPC/Action/actionNPCLerpAction.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

NPCLerpAction::NPCLerpAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void NPCLerpAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void NPCLerpAction::leave_() {
    if (auto* controller = mActor->getCharacterController())
        controller->setAngularVelocity(sead::Vector3f::zero);
}

void NPCLerpAction::loadParams_() {
    getStaticParam(&mRotateSpeed_s, "RotateSpeed");
    getStaticParam(&mArriveDist_s, "ArriveDist");
    getStaticParam(&mIsRotateByRot_s, "IsRotateByRot");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetRot_d, "TargetRot");
}

void NPCLerpAction::calc_() {
    ksys::act::ai::Action::calc_();
}

const char* NPCLerpAction::getASName() const {
    return mASName_s.cstr();
}

}  // namespace uking::action
