#include "Game/Actor/Behavior/behaviorEnemyNeckRotateToOffsetAng.h"

namespace uking::behavior {

EnemyNeckRotateToOffsetAng::EnemyNeckRotateToOffsetAng(const InitArg& arg) : EnemyNeckRotate(arg) {}

EnemyNeckRotateToOffsetAng::~EnemyNeckRotateToOffsetAng() = default;

bool EnemyNeckRotateToOffsetAng::init_(sead::Heap* heap) {
    return EnemyNeckRotate::init_(heap);
}

void EnemyNeckRotateToOffsetAng::enter() {
    EnemyNeckRotate::enter();
}

void EnemyNeckRotateToOffsetAng::calc() {
    EnemyNeckRotate::calc();
}

void EnemyNeckRotateToOffsetAng::leave() {
    EnemyNeckRotate::leave();
}

void EnemyNeckRotateToOffsetAng::loadParams() {
    EnemyNeckRotate::loadParams();
    getStaticParam(&mAngleXZ_s, "AngleXZ");
}

// FIXME: implement
void EnemyNeckRotateToOffsetAng::calcLookAtPos(sead::Vector3f* pos) {}

}  // namespace uking::behavior
