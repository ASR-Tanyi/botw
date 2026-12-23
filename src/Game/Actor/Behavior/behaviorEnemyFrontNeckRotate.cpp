#include "Game/Actor/Behavior/behaviorEnemyFrontNeckRotate.h"

namespace uking::behavior {

EnemyFrontNeckRotate::EnemyFrontNeckRotate(const InitArg& arg) : EnemyNeckRotate(arg) {}

EnemyFrontNeckRotate::~EnemyFrontNeckRotate() = default;

bool EnemyFrontNeckRotate::init_(sead::Heap* heap) {
    return EnemyNeckRotate::init_(heap);
}

void EnemyFrontNeckRotate::enter() {
    EnemyNeckRotate::enter();
}

void EnemyFrontNeckRotate::calc() {
    EnemyNeckRotate::calc();
}

void EnemyFrontNeckRotate::leave() {
    EnemyNeckRotate::leave();
}

void EnemyFrontNeckRotate::loadParams() {
    EnemyNeckRotate::loadParams();
    getStaticParam(&mFrontAngleXZ_s, "FrontAngleXZ");
}

// FIXME: implement
bool EnemyFrontNeckRotate::shouldStopLookAt() {
    return false;
}

}  // namespace uking::behavior
