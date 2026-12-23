#include "Game/Actor/Behavior/behaviorSetBattleNodeBasisSelfPosBattle.h"

namespace uking::behavior {

SetBattleNodeBasisSelfPosBattle::SetBattleNodeBasisSelfPosBattle(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetBattleNodeBasisSelfPosBattle::~SetBattleNodeBasisSelfPosBattle() = default;

bool SetBattleNodeBasisSelfPosBattle::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetBattleNodeBasisSelfPosBattle::enter() {}

void SetBattleNodeBasisSelfPosBattle::calc() {}

// FIXME: implement
void SetBattleNodeBasisSelfPosBattle::leave() {}

void SetBattleNodeBasisSelfPosBattle::loadParams() {
    getStaticParam(&mSetFlag_s, "SetFlag");
}

}  // namespace uking::behavior
