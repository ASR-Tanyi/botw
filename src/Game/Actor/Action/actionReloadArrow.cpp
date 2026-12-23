#include "Game/Actor/Action/actionReloadArrow.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ReloadArrow::ReloadArrow(const InitArg& arg) : ActionEx(arg) {}

ReloadArrow::~ReloadArrow() = default;

void ReloadArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionEx::enter_(params);
}

void ReloadArrow::leave_() {
    ActionEx::leave_();
}

void ReloadArrow::loadParams_() {
    if (!mActor->getParam())
        return;

    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void ReloadArrow::calc_() {
    ActionEx::calc_();
}

}  // namespace uking::action
