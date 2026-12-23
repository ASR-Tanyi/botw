#include "Game/Actor/Behavior/behaviorEnemyNoticeMasqueradeFlagSetter.h"

namespace uking::behavior {

EnemyNoticeMasqueradeFlagSetter::EnemyNoticeMasqueradeFlagSetter(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

EnemyNoticeMasqueradeFlagSetter::~EnemyNoticeMasqueradeFlagSetter() = default;

bool EnemyNoticeMasqueradeFlagSetter::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void EnemyNoticeMasqueradeFlagSetter::enter() {}

void EnemyNoticeMasqueradeFlagSetter::calc() {}

// FIXME: implement
void EnemyNoticeMasqueradeFlagSetter::leave() {}

void EnemyNoticeMasqueradeFlagSetter::loadParams() {
    getStaticParam(&mTiming_s, "Timing");
    getStaticParam(&mIsOn_s, "IsOn");
}

}  // namespace uking::behavior
