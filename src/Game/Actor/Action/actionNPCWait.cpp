#include "Game/Actor/Action/actionNPCWait.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actNPC.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::action {

NPCWait::NPCWait(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCWait::~NPCWait() = default;

bool NPCWait::init_(sead::Heap* heap) {
    mNPC = sead::DynamicCast<act::NPC>(mActor);
    return true;
}

void NPCWait::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!getASName().isEmpty())
        playAS(getASName().cstr(), *mIsIgnoreSameKey_s, 0, 0, -1.0f);
    if (auto* controller = mActor->getCharacterController())
        controller->setMoveSpeed(0);
    if (auto* nav_mesh_character = mActor->getNavMeshCharacter())
        nav_mesh_character->stopMaybe();
    mFlags.set(Flag::Changeable);
}

void NPCWait::leave_() {
    if (auto* nav_mesh_character = mActor->getNavMeshCharacter())
        nav_mesh_character->resumeMaybe();
}

void NPCWait::loadParams_() {
    getStaticParam(&mIsIgnoreSameKey_s, "IsIgnoreSameKey");
    getStaticParam(&mASName_s, "ASName");
}

void NPCWait::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
