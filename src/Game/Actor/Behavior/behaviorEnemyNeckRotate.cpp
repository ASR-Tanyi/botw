#include "Game/Actor/Behavior/behaviorEnemyNeckRotate.h"

namespace uking::behavior {

EnemyNeckRotate::EnemyNeckRotate(const InitArg& arg) : NeckControlBase(arg) {}

EnemyNeckRotate::~EnemyNeckRotate() = default;

bool EnemyNeckRotate::init_(sead::Heap* heap) {
    return NeckControlBase::init_(heap);
}

void EnemyNeckRotate::enter() {
    NeckControlBase::enter();
}

void EnemyNeckRotate::calc() {
    NeckControlBase::calc();
}

void EnemyNeckRotate::leave() {
    NeckControlBase::leave();
}

void EnemyNeckRotate::loadParams() {
    NeckControlBase::loadParams();
}

// FIXME: implement
void EnemyNeckRotate::calcLookAtPos(sead::Vector3f* pos) {}

}  // namespace uking::behavior
