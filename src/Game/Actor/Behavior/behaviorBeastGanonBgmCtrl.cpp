#include "Game/Actor/Behavior/behaviorBeastGanonBgmCtrl.h"

namespace uking::behavior {

BeastGanonBgmCtrl::BeastGanonBgmCtrl(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

BeastGanonBgmCtrl::~BeastGanonBgmCtrl() = default;

// FIXME: implement
bool BeastGanonBgmCtrl::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void BeastGanonBgmCtrl::enter() {}

// FIXME: implement
void BeastGanonBgmCtrl::calc() {}

void BeastGanonBgmCtrl::leave() {}

void BeastGanonBgmCtrl::loadParams() {
    getStaticParam(&mLevel_s, "Level");
}

// FIXME: implement
bool BeastGanonBgmCtrl::updateForPreDelete() {
    return true;
}

}  // namespace uking::behavior
