#include "Game/Actor/Behavior/behaviorPriestBossUrbosasFuryEShock.h"

namespace uking::behavior {

PriestBossUrbosasFuryEShock::PriestBossUrbosasFuryEShock(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

PriestBossUrbosasFuryEShock::~PriestBossUrbosasFuryEShock() = default;

bool PriestBossUrbosasFuryEShock::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void PriestBossUrbosasFuryEShock::enter() {}

void PriestBossUrbosasFuryEShock::calc() {}

void PriestBossUrbosasFuryEShock::leave() {}

void PriestBossUrbosasFuryEShock::loadParams() {
    getStaticParam(&mElectricShock_s, "ElectricShock");
    getAITreeVariable(&mPriestBossUrbosasFuryEShock_a, "PriestBossUrbosasFuryEShock");
}

}  // namespace uking::behavior
