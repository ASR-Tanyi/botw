#include "Game/Actor/Behavior/behaviorBossBgm.h"

namespace uking::behavior {

BossBgm::BossBgm(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

BossBgm::~BossBgm() = default;

bool BossBgm::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void BossBgm::enter() {}

void BossBgm::calc() {}

// FIXME: implement
void BossBgm::leave() {}

void BossBgm::loadParams() {
    getStaticParam(&mBossType_s, "BossType");
}

}  // namespace uking::behavior
