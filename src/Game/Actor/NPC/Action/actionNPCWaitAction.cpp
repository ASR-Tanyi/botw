#include "Game/Actor/NPC/Action/actionNPCWaitAction.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::action {

NPCWaitAction::NPCWaitAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void NPCWaitAction::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!getASName().isEmpty())
        playAS(getASName().cstr(), *mIsIgnoreSameKey_s, 0, 0, -1.0f);
    if (auto* controller = mActor->getCharacterController())
        controller->setMoveSpeed(0);
    if (auto* nav_mesh_character = mActor->getNavMeshCharacter())
        nav_mesh_character->stopMaybe();
    mFlags.set(Flag::Changeable);
}

void NPCWaitAction::leave_() {
    if (auto* nav_mesh_character = mActor->getNavMeshCharacter())
        nav_mesh_character->resumeMaybe();
}

void NPCWaitAction::loadParams_() {
    getStaticParam(&mIsIgnoreSameKey_s, "IsIgnoreSameKey");
    getStaticParam(&mASName_s, "ASName");
}

void NPCWaitAction::calc_() {
    if (auto* controller = mActor->getCharacterController())
        controller->setAngularVelocity(sead::Vector3f::zero);
    else
        setFailed();
}

}  // namespace uking::action
