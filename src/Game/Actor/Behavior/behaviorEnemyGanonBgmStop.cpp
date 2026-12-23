#include "Game/Actor/Behavior/behaviorEnemyGanonBgmStop.h"

namespace uking::behavior {

EnemyGanonBgmStop::EnemyGanonBgmStop(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

EnemyGanonBgmStop::~EnemyGanonBgmStop() = default;

bool EnemyGanonBgmStop::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void EnemyGanonBgmStop::enter() {}

// FIXME: implement
void EnemyGanonBgmStop::calc() {}

void EnemyGanonBgmStop::leave() {}

void EnemyGanonBgmStop::loadParams() {}

}  // namespace uking::behavior
