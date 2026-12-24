#include "Game/Actor/AI/aiCircleMove.h"
#include <cmath>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

CircleMove::CircleMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

CircleMove::~CircleMove() = default;

bool CircleMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void CircleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mDirSign = 1.0f;

    switch (checkRange()) {
    case RangeState::TooFar:
        changeToApproachChild();
        break;
    case RangeState::TooClose:
        changeToMoveAwayChild();
        break;
    default:
        moveToNextCirclePos(false);
        break;
    }
}

void CircleMove::calc_() {
    auto* child = getCurrentChild();
    const bool is_done = child->isFinished() || child->isFailed();
    if (is_done) {
        if (child->isFinished())
            moveToNextCirclePos(false);
        else
            setFailed();
    } else if (child->isChangeable()) {
        if (isCurrentChild("近づき")) {
            if (checkRange() != RangeState::TooFar) {
                moveToNextCirclePos(false);
                return;
            }
        } else if (isCurrentChild("遠ざかり")) {
            if (checkRange() != RangeState::TooClose) {
                moveToNextCirclePos(false);
                return;
            }
        }
    }

    if (isCurrentChild("移動")) {
        advanceAngle();
        sead::Vector3f pos;
        calcCirclePos(&pos, mAngle, getCircleRadius());
        updateChildTargetPos(pos);
    } else if (isCurrentChild("近づき")) {
        sead::Vector3f pos;
        getCenterPos(&pos);
        child->setDynamicParam(pos, "TargetPos");
    } else if (isCurrentChild("遠ざかり")) {
        sead::Vector3f pos;
        calcNearestPosOnCircle(&pos);
        child->setDynamicParam(pos, "TargetPos");
    }
}

void CircleMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void CircleMove::updateChildTargetPos(const sead::Vector3f& pos) {
    getCurrentChild()->setDynamicParam(pos, "TargetPos");
}

void CircleMove::calcCirclePos(sead::Vector3f* pos, f32 angle, f32 radius) const {
    if (!pos)
        return;
    getCenterPos(pos);
    pos->x += std::sin(angle) * radius;
    pos->z += std::cos(angle) * radius;
}

void CircleMove::changeToMoveChild(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("移動", &params);
}

CircleMove::RangeState CircleMove::checkRange() const {
    sead::Vector3f diff;
    getCenterPos(&diff);
    diff = mActor->getMtx().getTranslation() - diff;
    const f32 distance = sead::Vector2f(diff.x, diff.z).length() - getCircleRadius();
    if (sead::Mathf::abs(distance) > *mRadiusMargin_s)
        return distance < 0.0f ? RangeState::TooClose : RangeState::TooFar;
    return RangeState::InRange;
}

void CircleMove::advanceAngle() {
    f32 rot_speed = *mSpeed_s / getCircleRadius();
    rot_speed = mDirSign * rot_speed;
    mAngle = ksys::util::wrapAngle(rot_speed * ksys::VFR::instance()->getDeltaFrame() + mAngle);
}

void CircleMove::changeToApproachChild() {
    sead::Vector3f pos;
    getCenterPos(&pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("近づき", &params);
}

void CircleMove::changeToMoveAwayChild() {
    sead::Vector3f pos;
    calcNearestPosOnCircle(&pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("遠ざかり", &params);
}

void CircleMove::moveToNextCirclePos(bool keep_direction) {
    sead::Vector3f center;
    getCenterPos(&center);
    sead::Vector3f dir = mActor->getMtx().getTranslation() - center;
    dir.y = 0.0f;
    dir.normalize();
    mAngle = std::atan2(dir.x, dir.z);
    if (!keep_direction)
        decideDirectionSign(mAngle);

    advanceAngle();
    sead::Vector3f pos;
    calcCirclePos(&pos, mAngle, getCircleRadius());
    changeToMoveChild(pos);
}

// NON_MATCHING: the direction is kept in general purpose registers in the original
void CircleMove::calcNearestPosOnCircle(sead::Vector3f* pos) const {
    if (!pos)
        return;

    sead::Vector3f center;
    getCenterPos(&center);
    sead::Vector3f diff = mActor->getMtx().getTranslation() - center;
    diff.y = 0.0f;
    sead::Vector3f dir;
    if (diff.length() > 0.0f) {
        diff.normalize();
        dir = diff;
    } else {
        sead::Vector3f front = mActor->getMtx().getBase(2);
        front.normalize();
        if (sead::Vector2f(front.x, front.z).length() > 0.0f) {
            front.y = 0.0f;
            front.normalize();
            dir = front;
        } else {
            dir = sead::Vector3f(0.0f, 0.0f, 1.0f);
        }
    }

    *pos = center + dir * getCircleRadius();
}

// NON_MATCHING: the check for a random direction is optimized out in some branches (stack layout,
// regalloc)
void CircleMove::decideDirectionSign(f32 angle) {
    s32 direction = *mDirection_s;
    if (direction == 3) {
        direction = 2;
        auto* actor = mActor;
        const sead::Vector3f actor_pos = actor->getMtx().getTranslation();
        const f32 radius = getCircleRadius();
        if (radius > 0.0f) {
            const f32 rot_speed = sead::Mathf::abs(*mSpeed_s / radius);

            f32 angle1, angle2;
            sead::Vector3f pos1, pos2;
            calcCirclePos(&pos1, ksys::util::wrapAngle(rot_speed + angle), radius);
            calcCirclePos(&pos2, ksys::util::wrapAngle(angle - rot_speed), radius);
            pos1 = pos1 - actor_pos;
            pos2 = pos2 - actor_pos;

            sead::Vector3f front;
            front.setRotated(actor->getMtx(), sead::Vector3f(0.0f, 0.0f, 1.0f));

            sead::Vector3f axis;
            angle1 = 0.0f;
            angle2 = 0.0f;
            ksys::util::calcRotationAxisAndAngle(&axis, &angle1, front, pos1, sead::Vector3f::ey);
            ksys::util::calcRotationAxisAndAngle(&axis, &angle2, front, pos2, sead::Vector3f::ey);
            direction = angle1 < angle2 ? 0 : angle1 > angle2 ? 1 : direction;
        }
    }

    if (direction == 2)
        direction = sead::GlobalRandom::instance()->getU32() & 1;

    switch (direction) {
    case 0:
        mDirSign = 1.0f;
        break;
    case 1:
        mDirSign = -1.0f;
        break;
    default:
        mDirSign = 1.0f;
        break;
    }
}

void CircleMove::loadParams_() {
    getStaticParam(&mDirection_s, "Direction");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mRadiusMargin_s, "RadiusMargin");
    getStaticParam(&mSpeed_s, "Speed");
}

}  // namespace uking::ai
