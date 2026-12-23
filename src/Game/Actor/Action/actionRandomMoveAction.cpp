#include "Game/Actor/Action/actionRandomMoveAction.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::action {

RandomMoveAction::RandomMoveAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void RandomMoveAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void RandomMoveAction::leave_() {
    if (auto* nav_mesh_character = mActor->getNavMeshCharacter())
        nav_mesh_character->stopMaybe();
    if (auto* controller = mActor->getCharacterController()) {
        controller->sub_7100F5EDD8(1.0f);
        controller->sub_7100F5EDE0(0);
    }
}

void RandomMoveAction::resumeNavMeshMove(ksys::phys::CharacterController* controller,
                                         ksys::phys::NavMeshCharacter* nav_mesh_character) {
    nav_mesh_character->resumeMaybe();
}

void RandomMoveAction::loadParams_() {
    getStaticParam(&mIsSuccessWhenGoalReached_s, "IsSuccessWhenGoalReached");
}

void RandomMoveAction::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
