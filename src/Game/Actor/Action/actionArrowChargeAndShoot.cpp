#include "Game/Actor/Action/actionArrowChargeAndShoot.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Action/actionWeaponRequest.h"

namespace uking::action {

ArrowChargeAndShoot::ArrowChargeAndShoot(const InitArg& arg) : ShootArrow(arg) {}

ArrowChargeAndShoot::~ArrowChargeAndShoot() = default;

bool ArrowChargeAndShoot::init_(sead::Heap* heap) {
    return ShootArrow::init_(heap);
}

void ArrowChargeAndShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ShootArrow::enter_(params);
}

void ArrowChargeAndShoot::leave_() {
    if (ai::isEquippedWeaponArrowNocked(mActor, *mWeaponIdx_s))
        requestWeaponAction(mActor, *mWeaponIdx_s, 5);
}

void ArrowChargeAndShoot::loadParams_() {
    ShootArrow::loadParams_();
}

void ArrowChargeAndShoot::calc_() {
    ShootArrow::calc_();
    if (ai::checkASTriggerEvent(mActor, 0x37, nullptr, 0, 0))
        requestWeaponAction(mActor, *mWeaponIdx_s, 4);
}

}  // namespace uking::action
