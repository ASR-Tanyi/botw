#include "Game/Actor/AI/aiLynelRoam.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actGravityUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

LynelRoam::LynelRoam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelRoam::~LynelRoam() = default;

bool LynelRoam::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

inline void LynelRoam::resetFreeTimer() {
    const s32 min = *mFreeIntervalMin_s;
    const s32 max = *mFreeIntervalMax_s;
    _c8.reset(sead::GlobalRandom::instance()->getS32Range(min, max));
}

inline bool LynelRoam::findPosInFront(sead::Vector3f* pos) const {
    sead::Vector3f front;
    act::getActorFrontOnGravityPlane(&front, mActor);
    return findPosInDir(pos, front);
}

inline bool LynelRoam::findPosBehind(sead::Vector3f* pos) const {
    sead::Vector3f front;
    act::getActorFrontOnGravityPlane(&front, mActor);
    return findPosInDir(pos, -front);
}

inline void LynelRoam::changeToRotate(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("回転", &params);
}

void LynelRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 time = *mNoSpAttackMoveTime_s;
    mNoSpAttackMoveTimer.setRange(time, time);
    mNoSpAttackMoveTimer.reset();
    resetFreeTimer();
    mNoMoveTimer.reset(*mNoMoveTime_s);

    sead::Vector3f pos;
    if (findRandomPos(&pos) || findPosInFront(&pos))
        changeToMove(pos);
    else
        changeChild("待機");
}

void LynelRoam::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool LynelRoam::findRandomPos(sead::Vector3f* pos) const {
    const auto current_pos = mActor->getMtx().getTranslation();
    sead::Vector3f front;
    act::getActorFrontOnGravityPlane(&front, mActor);
    const f32 angle = sead::GlobalRandom::instance()->getF32() * sead::Mathf::deg2rad(120);
    sead::Vector3f dir = front;
    ksys::util::rotateY(&dir, angle);

    for (s32 i = 0; i < 3; ++i) {
        sead::Vector3f hit_pos;
        if (act::checkNavMeshLineOfSightAlongDir(mActor, dir, &hit_pos, *mTargetDistMax_s, -1, -1,
                                                 -1, -1)) {
            *pos = hit_pos;
            return true;
        }
        const f32 dx = hit_pos.x - current_pos.x;
        const f32 dz = hit_pos.z - current_pos.z;
        if (dx * dx + dz * dz >= sead::Mathf::square(*mTargetDistMin_s)) {
            *pos = hit_pos;
            return true;
        }
        ksys::util::rotateY(&dir, sead::Mathf::deg2rad(120));
    }
    return false;
}

void LynelRoam::changeToMove(const sead::Vector3f& pos) {
    if (!isCurrentChild("移動")) {
        const s32 min = *mMoveIntervalMin_s;
        const s32 max = *mMoveIntervalMax_s;
        _e0.reset(sead::GlobalRandom::instance()->getS32Range(min, max));
    }
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("移動", &params);
}

inline void LynelRoam::changeToSearch() {
    if (s32(sead::GlobalRandom::instance()->getU32(100)) < *mFreePer_s)
        changeChild("暇つぶし");
    else
        changeChild("索敵");
}

inline bool LynelRoam::isFacingAwayFromHome() const {
    sead::Vector3f front;
    act::getActorFrontOnGravityPlane(&front, mActor);
    const sead::Vector3f back = -front;
    sead::Vector3f dir = *mCentralPos_d - mActor->getMtx().getTranslation();
    dir.y = 0;
    dir.normalize();
    return back.dot(dir) >= std::cos(sead::Mathf::deg2rad(30));
}

inline bool LynelRoam::isWaiting() const {
    if (isCurrentChild("暇つぶし"))
        return false;
    return isCurrentChild("待機");
}

inline void LynelRoam::changeToWaitOrSearch() {
    if (!_c8.hasEnded())
        changeChild("待機");
    else
        changeToSearch();
}

inline bool LynelRoam::isBlockedAhead() const {
    sead::Vector3f front;
    act::getActorFrontOnGravityPlane(&front, mActor);
    return act::isNavMeshPathBlocked(mActor, front, *mTargetDistMin_s, nullptr, true, nullptr);
}

// NON_MATCHING: addresses of the timers
void LynelRoam::calc_() {
    const bool is_player_behind = mNoSpAttackMoveTimer.updateOrReset(isPlayerBehindWithinRange());
    const bool should_stay = is_player_behind & !mNoSpAttackMoveTimer.hasEnded();
    if (!mNoMoveTimer.hasEnded())
        mNoMoveTimer.update();
    if (!_c8.hasEnded())
        _c8.update();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("移動")) {
            mNoMoveTimer.reset(*mNoMoveTime_s);
            if (isBlockedAhead()) {
                if (!should_stay)
                    changeToRotate();
                else
                    changeToWaitOrSearch();
            } else {
                changeToWaitOrSearch();
            }
        } else if (isCurrentChild("回転")) {
            changeToWaitOrSearch();
        } else {
            const bool is_waiting = isWaiting();
            if (is_waiting) {
                if (!mNoMoveTimer.hasEnded() || !tryChangeToMove())
                    changeToRotate();
            } else {
                resetFreeTimer();
                if (!mNoMoveTimer.hasEnded() || !tryChangeToMove())
                    changeChild("待機");
            }
        }
    } else if (child->isChangeable()) {
        if (isCurrentChild("移動")) {
            if (_e0.hasEnded()) {
                mNoMoveTimer.reset(*mNoMoveTime_s);
                if (isBlockedAhead()) {
                    if (!should_stay)
                        changeToRotate();
                    else
                        changeToWaitOrSearch();
                } else {
                    changeToWaitOrSearch();
                }
            }
        } else if (isCurrentChild("回転")) {
        } else if (isCurrentChild("暇つぶし")) {
        } else if (isCurrentChild("待機")) {
            if (mNoMoveTimer.hasEnded() && mRepathTimer.hasEnded()) {
                sead::Vector3f pos;
                findRandomPos(&pos);
                changeToMove(pos);
                return;
            }
            if (_c8.hasEnded()) {
                if (isFacingAwayFromHome())
                    changeToRotateTowardsHome();
                else
                    changeToSearch();
                return;
            }
        }
    }

    if (isCurrentChild("移動")) {
        _e0.update();
        updatePath();
    }
}

bool LynelRoam::isPlayerBehindWithinRange() const {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&act::getPlayerLink(), &accessor);
    sead::Vector3f dir =
        accessor.getActorMtx().getTranslation() - mActor->getMtx().getTranslation();
    dir.y = 0;
    const f32 distance = dir.normalize();
    if (distance > *mSpAttackServiceDist_s)
        return false;
    const auto front = mActor->getMtx().getBase(2);
    return dir.dot(-front) >= std::cos(*mSpAttackServiceAngle_s);
}

void LynelRoam::changeToRotate() {
    sead::Vector3f pos;
    if (!findRandomPos(&pos)) {
        sead::Vector3f dir;
        act::getActorFrontOnGravityPlane(&dir, mActor);
        const f32 sign = s32(sead::GlobalRandom::instance()->getU32() & 2) - 1;
        ksys::util::rotateY(&dir, sign * sead::Mathf::deg2rad(40));
        pos.setAdd(mActor->getMtx().getTranslation(), dir);
    }
    changeToRotate(pos);
}

bool LynelRoam::tryChangeToMove() {
    sead::Vector3f pos;
    if (findRandomPos(&pos) || findPosInFront(&pos) || findPosBehind(&pos)) {
        changeToMove(pos);
        return true;
    }
    return false;
}

void LynelRoam::changeToRotateTowardsHome() {
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    sead::Vector3f dir = *mCentralPos_d - pos;
    dir.y = 0;
    if (dir.x * dir.x + dir.z * dir.z < 1.0f)
        dir.normalize();
    const f32 rate = sead::GlobalRandom::instance()->getF32() * 2.0f - 1.0f;
    ksys::util::rotateY(&dir, rate * sead::Mathf::deg2rad(30));
    const sead::Vector3f target_pos = pos + dir;
    changeToRotate(target_pos);
}

void LynelRoam::updatePath() {
    if (!mRepathTimer.hasEnded()) {
        mRepathTimer.update();
        return;
    }

    const auto pos = mActor->getMtx().getTranslation();
    const f32 dx = pos.x - mCentralPos_d->x;
    const f32 dz = pos.z - mCentralPos_d->z;
    if (dx * dx + dz * dz > sead::Mathf::square(*mTerritory_s)) {
        sead::Vector3f new_pos;
        if (findPosTowardsHome(&new_pos)) {
            mRepathTimer.reset(*mRepathTime_s);
            changeToMove(new_pos);
        }
        return;
    }

    if (isFacingAwayFromHome()) {
        const auto current_pos = mActor->getMtx().getTranslation();
        const f32 x = current_pos.x - mCentralPos_d->x;
        const f32 z = current_pos.z - mCentralPos_d->z;
        if (!(x * x + z * z <= sead::Mathf::square(*mTerritory_s * 0.5f))) {
            sead::Vector3f new_pos;
            if (findPosBehind(&new_pos)) {
                mRepathTimer.reset(*mRepathTime_s);
                changeToMove(new_pos);
            }
            return;
        }
    }

    sead::Vector3f new_pos;
    if (findPosInFront(&new_pos)) {
        mRepathTimer.reset(*mRepathTime_s);
        changeToMove(new_pos);
    }
}

bool LynelRoam::findPosInDir(sead::Vector3f* pos, const sead::Vector3f& dir) const {
    const f32 angles[] = {
        sead::GlobalRandom::instance()->getF32Range(sead::Mathf::deg2rad(-10),
                                                    sead::Mathf::deg2rad(10)),
        sead::GlobalRandom::instance()->getF32Range(sead::Mathf::deg2rad(-10),
                                                    sead::Mathf::deg2rad(10)) +
            sead::Mathf::deg2rad(45),
        sead::GlobalRandom::instance()->getF32Range(sead::Mathf::deg2rad(-10),
                                                    sead::Mathf::deg2rad(10)) +
            sead::Mathf::deg2rad(-45),
    };
    for (f32 angle : angles) {
        sead::Vector3f rotated_dir = dir;
        ksys::util::rotateY(&rotated_dir, angle);
        sead::Vector3f hit_pos;
        if (act::checkNavMeshLineOfSightAlongDir(mActor, rotated_dir, &hit_pos, *mTargetDistMax_s,
                                                 *mTargetDistMax_s - *mTargetDistMin_s, -1, -1,
                                                 -1)) {
            *pos = hit_pos;
            return true;
        }
    }
    return false;
}

bool LynelRoam::findPosTowardsHome(sead::Vector3f* pos) const {
    const auto current_pos = mActor->getMtx().getTranslation();
    sead::Vector3f dir = *mCentralPos_d - current_pos;
    dir.y = 0;
    dir.normalize();

    const f32 dx = current_pos.x - mCentralPos_d->x;
    const f32 dz = current_pos.z - mCentralPos_d->z;
    if (dx * dx + dz * dz > sead::Mathf::square(*mTerritory_s * 2.0f))
        return findPosInDir(pos, dir);

    sead::Vector3f front;
    act::getActorFrontOnGravityPlane(&front, mActor);
    sead::Vector3f average_dir = front * 0.5f + dir * 0.5f;
    if (average_dir.x == 0 && average_dir.y == 0 && average_dir.z == 0) {
        average_dir = front;
        const f32 sign = s32(sead::GlobalRandom::instance()->getU32() & 2) - 1;
        ksys::util::rotateY(&average_dir, sign * sead::Mathf::piHalf());
    }
    return findPosInDir(pos, average_dir);
}

void LynelRoam::loadParams_() {
    getStaticParam(&mFreeIntervalMin_s, "FreeIntervalMin");
    getStaticParam(&mFreeIntervalMax_s, "FreeIntervalMax");
    getStaticParam(&mFreePer_s, "FreePer");
    getStaticParam(&mMoveIntervalMin_s, "MoveIntervalMin");
    getStaticParam(&mMoveIntervalMax_s, "MoveIntervalMax");
    getStaticParam(&mNoMoveTime_s, "NoMoveTime");
    getStaticParam(&mNoSpAttackMoveTime_s, "NoSpAttackMoveTime");
    getStaticParam(&mSpAttackServiceTime_s, "SpAttackServiceTime");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTerritory_s, "Territory");
    getStaticParam(&mTargetDistMin_s, "TargetDistMin");
    getStaticParam(&mTargetDistMax_s, "TargetDistMax");
    getStaticParam(&mSpAttackServiceDist_s, "SpAttackServiceDist");
    getStaticParam(&mSpAttackServiceAngle_s, "SpAttackServiceAngle");
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

}  // namespace uking::ai
