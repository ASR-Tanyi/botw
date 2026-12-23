#include "Game/Actor/Action/actionWizzrobeVisibleWalk.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

WizzrobeVisibleWalk::WizzrobeVisibleWalk(const InitArg& arg) : LevelFlyMove(arg) {}

WizzrobeVisibleWalk::~WizzrobeVisibleWalk() = default;

bool WizzrobeVisibleWalk::init_(sead::Heap* heap) {
    return LevelFlyMove::init_(heap);
}

void WizzrobeVisibleWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    mFailMoveTimer = ksys::Timer(*mFailMoveTimer_s, *mFailMoveTimer_s);
    LevelFlyMove::enter_(params);
    _174 = -1.0f;
}

void WizzrobeVisibleWalk::leave_() {
    LevelFlyMove::leave_();
}

void WizzrobeVisibleWalk::loadParams_() {
    LevelFlyMove::loadParams_();
    getStaticParam(&mAddTargetDist_s, "AddTargetDist");
    getStaticParam(&mFailMoveTimer_s, "FailMoveTimer");
    getStaticParam(&mIsCheckAnmSeqCancel_s, "IsCheckAnmSeqCancel");
    getStaticParam(&mIsNoBrake_s, "IsNoBrake");
}

void WizzrobeVisibleWalk::calc_() {
    LevelFlyMove::calc_();
}

bool WizzrobeVisibleWalk::isWithinHorizontalFinRadius() const {
    if (*mAddTargetDist_s > 0)
        return false;
    return LevelFlyMove::isWithinHorizontalFinRadius();
}

void WizzrobeVisibleWalk::getTargetPos(sead::Vector3f* pos) const {
    const bool was_ended = mFlags.isAnyOn({Flag::Finished, Flag::Failed});
    LevelFlyMove::getTargetPos(pos);
    if (!was_ended)
        return;
    const sead::Vector3f offset{0, 0, *mAddTargetDist_s};
    sead::Vector3f target;
    target.setMul(mActor->getMtx(), offset);
    pos->x = target.x;
    pos->z = target.z;
}

void WizzrobeVisibleWalk::updateMoveSpeed(ksys::VFRValue* speed, const sead::Vector3f& front_dir,
                                          const sead::Vector3f& target_dir, f32 max_speed) {
    if (!speed)
        return;

    if (!*mIsNoBrake_s) {
        LevelFlyMove::updateMoveSpeed(speed, front_dir, target_dir, max_speed);
        return;
    }

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, front_dir, target_dir, sead::Vector3f::ey);
    const f32 step = sead::Mathf::max(speed->value, *mXZSpeed_s) * 0.1f;
    const f32 target_speed = *mXZSpeed_s;
    speed->chase(target_speed, step);
    speed->setToMin(max_speed);
    speed->updateStats();
}

}  // namespace uking::action
