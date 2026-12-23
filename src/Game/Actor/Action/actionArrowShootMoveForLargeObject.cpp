#include "Game/Actor/Action/actionArrowShootMoveForLargeObject.h"

namespace uking::action {

ArrowShootMoveForLargeObject::ArrowShootMoveForLargeObject(const InitArg& arg)
    : ArrowShootMove(arg) {}

ArrowShootMoveForLargeObject::~ArrowShootMoveForLargeObject() = default;

void ArrowShootMoveForLargeObject::enter_(ksys::act::ai::InlineParamPack* params) {
    ArrowShootMove::enter_(params);
    mHasStuck = false;
}

void ArrowShootMoveForLargeObject::loadParams_() {
    ArrowShootMove::loadParams_();
    getStaticParam(&mRayCastDist_s, "RayCastDist");
    getStaticParam(&mCallSEKeyAtStick_s, "CallSEKeyAtStick");
    getDynamicParam(&mIsReInitShoot_d, "IsReInitShoot");
}

void ArrowShootMoveForLargeObject::calc_() {
    if (*mIsReInitShoot_d)
        initShoot();
    ArrowShootMove::calc_();
}

f32 ArrowShootMoveForLargeObject::getStickOffset() {
    return *mRayCastDist_s * 0.5f;
}

f32 ArrowShootMoveForLargeObject::getRayCastExtraDist() {
    return *mRayCastDist_s;
}

}  // namespace uking::action
