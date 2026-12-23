#include "Game/Actor/Behavior/behaviorEnemyKeepAnimeDriven.h"

namespace uking::behavior {

EnemyKeepAnimeDriven::EnemyKeepAnimeDriven(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

EnemyKeepAnimeDriven::~EnemyKeepAnimeDriven() = default;

bool EnemyKeepAnimeDriven::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void EnemyKeepAnimeDriven::enter() {}

void EnemyKeepAnimeDriven::calc() {}

// FIXME: implement
void EnemyKeepAnimeDriven::leave() {}

void EnemyKeepAnimeDriven::loadParams() {
    getStaticParam(&mTransBoneName_s, "TransBoneName");
}

}  // namespace uking::behavior
