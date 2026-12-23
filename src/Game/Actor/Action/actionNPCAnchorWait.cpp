#include "Game/Actor/Action/actionNPCAnchorWait.h"
#include "Game/Actor/actNPC.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::action {

NPCAnchorWait::NPCAnchorWait(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCAnchorWait::~NPCAnchorWait() = default;

bool NPCAnchorWait::init_(sead::Heap* heap) {
    mNPC = sead::DynamicCast<act::NPC>(mActor);
    return true;
}

void NPCAnchorWait::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void NPCAnchorWait::leave_() {
    mIsAnchorMessageSent = false;
    if (auto* nav_mesh_character = mActor->getNavMeshCharacter())
        nav_mesh_character->resumeMaybe();
}

void NPCAnchorWait::loadParams_() {
    getDynamicParam(&mIsRainAnchor_d, "IsRainAnchor");
    getDynamicParam(&mIsStartSameAS_d, "IsStartSameAS");
    getDynamicParam(&mASName_d, "ASName");
}

void NPCAnchorWait::calc_() {
    ksys::act::ai::Action::calc_();
}

const char* NPCAnchorWait::getASName() const {
    return mASName_d.cstr();
}

}  // namespace uking::action
