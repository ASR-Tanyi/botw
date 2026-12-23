#include "Game/Actor/Action/actionSpinFlyAttack.h"

namespace uking::action {

SpinFlyAttack::SpinFlyAttack(const InitArg& arg) : LinearFlyAttack(arg) {}

SpinFlyAttack::~SpinFlyAttack() = default;

bool SpinFlyAttack::init_(sead::Heap* heap) {
    return LinearFlyAttack::init_(heap);
}

void SpinFlyAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    LinearFlyAttack::enter_(params);
    mRotSpeed.value = mRotSpeed.prev_value = 0;
}

void SpinFlyAttack::leave_() {
    LinearFlyAttack::leave_();
}

void SpinFlyAttack::loadParams_() {
    LinearFlyAttack::loadParams_();
    getStaticParam(&mRotSpeed_s, "RotSpeed");
}

void SpinFlyAttack::calc_() {
    mRotSpeed.lerp(*mRotSpeed_s, 0.5f);
    mRotSpeed.updateStats();
    LinearFlyAttack::calc_();
}

}  // namespace uking::action
