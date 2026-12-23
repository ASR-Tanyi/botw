#include "Game/Actor/Behavior/behaviorEnemyGanonBgmStop.h"

namespace uking::behavior {

EnemyGanonBgmStop::EnemyGanonBgmStop(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

EnemyGanonBgmStop::~EnemyGanonBgmStop() = default;

bool EnemyGanonBgmStop::init_(sead::Heap* heap) {
    return true;
}

void EnemyGanonBgmStop::enter() {
    _28 = false;
}

// FIXME: implement
void EnemyGanonBgmStop::calc() {}

void EnemyGanonBgmStop::leave() {}

void EnemyGanonBgmStop::loadParams() {}

}  // namespace uking::behavior
