#include "Game/Actor/Action/actionLevelFlyMoveBase.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFRValue.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

LevelFlyMoveBase::LevelFlyMoveBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LevelFlyMoveBase::~LevelFlyMoveBase() {
    mRefPosVibrateChecker.release();
}

bool LevelFlyMoveBase::init_(sead::Heap* heap) {
    return mRefPosVibrateChecker.acquire(heap, mRefPosVibrateChecker_a);
}

void LevelFlyMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void LevelFlyMoveBase::leave_() {
    auto* actor = mActor;
    mCCAccessor.resetRigidBodyMotion(actor);
    mCCAccessor.resetMotionType(mCCAccessor.getCharacterController(actor));
    mFlyHeightMinCheck.resetOnLeave();
}

void LevelFlyMoveBase::loadParams_() {
    getStaticParam(&mXZSpeed_s, "XZSpeed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mHorizontalFinRadius_s, "HorizontalFinRadius");
    getStaticParam(&mVerticalFinLength_s, "VerticalFinLength");
    getStaticParam(&mTargetHeightOffset_s, "TargetHeightOffset");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mRiseSpeed_s, "RiseSpeed");
    getStaticParam(&mDownSpeed_s, "DownSpeed");
    getStaticParam(&mCheckStopSpeed_s, "CheckStopSpeed");
    getStaticParam(&mVibrateMemoryStep_s, "VibrateMemoryStep");
    getStaticParam(&mVibrateCheckFrame_s, "VibrateCheckFrame");
    getStaticParam(&mVibrateStopCheck_s, "VibrateStopCheck");
    getStaticParam(&mIsOverRise_s, "IsOverRise");
    getStaticParam(&mIsSlowDownNearGoal_s, "IsSlowDownNearGoal");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    // FIXME: CALL sub_71006F3DF8 @ 0x71006f3df8
    mFlyHeightMinCheck.loadParams();
    getAITreeVariable(&mRefPosVibrateChecker_a, "RefPosVibrateChecker");
}

void LevelFlyMoveBase::calc_() {
    if (isFinished() || isFailed())
        return;

    if (*mVibrateMemoryStep_s > 0 && *mVibrateCheckFrame_s > 0) {
        if (auto* checker = mRefPosVibrateChecker.get())
            checker->update(mActor->getMtx().getTranslation());
    }

    if (isTargetReached())
        setFinished();
    else
        calcFlyToTargetWithCC();
}

bool LevelFlyMoveBase::isTargetReached() const {
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    sead::Vector3f target_pos;
    getTargetPos(&target_pos);
    return sead::Vector2f(target_pos.x - pos.x, target_pos.z - pos.z).length() <=
               *mHorizontalFinRadius_s &&
           sead::Mathf::abs(target_pos.y - pos.y) <= *mVerticalFinLength_s;
}

bool LevelFlyMoveBase::isWithinHorizontalFinRadius() const {
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    sead::Vector3f target_pos;
    getTargetPos(&target_pos);
    return sead::Vector2f(target_pos.x - pos.x, target_pos.z - pos.z).length() <=
           *mHorizontalFinRadius_s;
}

void LevelFlyMoveBase::getTargetPos(sead::Vector3f* pos) const {
    if (!pos)
        return;
    pos->e = mTargetPos_d->e;
    pos->y += *mTargetHeightOffset_s;
}

// NON_MATCHING: axis and target_pos are swapped on the stack
void LevelFlyMoveBase::updateMoveSpeed(ksys::VFRValue* speed, const sead::Vector3f& front_dir,
                                       const sead::Vector3f& target_dir, f32 max_speed) {
    if (!speed)
        return;

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, front_dir, target_dir, sead::Vector3f::ey);

    f32 step = sead::Mathf::max(speed->value, *mXZSpeed_s) * 0.1f;
    bool near_goal = false;
    if (*mIsSlowDownNearGoal_s) {
        const sead::Vector3f pos = mActor->getMtx().getTranslation();
        sead::Vector3f target_pos;
        getTargetPos(&target_pos);
        near_goal = sead::Vector2f(target_pos.x - pos.x, target_pos.z - pos.z).length() <=
                    *mHorizontalFinRadius_s * 2;
    }

    if (near_goal && isWithinHorizontalFinRadius()) {
        const f32 target_speed = 0;
        speed->chase(target_speed, step);
    } else if (near_goal || angle > *mRotSpd_s * 2.5) {
        const f32 target_speed = *mXZSpeed_s * 0.5f;
        speed->chase(target_speed, step * 0.5f);
    } else {
        const f32 target_speed = *mXZSpeed_s;
        speed->chase(target_speed, step);
    }

    speed->setToMin(max_speed);
    speed->updateStats();
}

void LevelFlyMoveBase::updateVerticalSpeedAndASKey(ksys::VFRValue* speed, f32 height_diff,
                                                   f32 max_speed) {
    if (height_diff >= 0) {
        speed->chase(*mRiseSpeed_s, *mRiseSpeed_s * 0.1f);
        if (!*mIsOverRise_s)
            speed->setToMin(max_speed);
    } else {
        const f32 step = *mDownSpeed_s * 0.1f;
        const f32 target_speed = -*mDownSpeed_s;
        speed->chase(target_speed, step);
        if (!*mIsOverRise_s)
            speed->setToMax(-max_speed);
    }
    speed->updateStats();
    mActor->getASList()->x_6(speed->value, 10, 0);
}

}  // namespace uking::action
