#include "Game/Actor/Behavior/behaviorCharacterControllerFormChange.h"

namespace uking::behavior {

CharacterControllerFormChange::CharacterControllerFormChange(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

CharacterControllerFormChange::~CharacterControllerFormChange() = default;

// FIXME: implement
bool CharacterControllerFormChange::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void CharacterControllerFormChange::enter() {}

void CharacterControllerFormChange::calc() {}

// FIXME: implement
void CharacterControllerFormChange::leave() {}

void CharacterControllerFormChange::loadParams() {
    getStaticParam(&mEnterState_s, "EnterState");
    getStaticParam(&mIsRestoreWhenLeave_s, "IsRestoreWhenLeave");
}

}  // namespace uking::behavior
