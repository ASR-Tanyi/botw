#include "Game/Actor/AI/aiOctarockBattle.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Camera/CameraUtil.h"

namespace uking::ai {

OctarockBattle::OctarockBattle(const InitArg& arg) : ShootingEnemyBattle(arg) {}

OctarockBattle::~OctarockBattle() = default;

bool OctarockBattle::init_(sead::Heap* heap) {
    if (!ShootingEnemyBattle::init_(heap))
        return false;
    _118 = 0;
    return true;
}

void OctarockBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    ShootingEnemyBattle::enter_(params);
    mOutScreenAttackCount = _118;
    if (*mIsFirstAttackIntervalZero_s && !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_4)) {
        setAttackTimer(0);
    }
}

void OctarockBattle::leave_() {
    _118 = mOutScreenAttackCount;
    ShootingEnemyBattle::leave_();
}

void OctarockBattle::calc_() {
    auto* child = getCurrentChild();
    if (isCurrentChild("吐き出し攻撃") || isCurrentChild("画面外吐き出し攻撃")) {
        if (!mIsInCameraView && !isOutOfCameraView())
            mIsInCameraView = true;

        if (child->isFinished() || child->isFailed()) {
            if (child->isFailed()) {
                setFailed();
            } else {
                resetAttackIntervalTimer();
                changeToBattlePrepare();
            }
        } else {
            const bool is_in_camera_view = mIsInCameraView;
            const auto& target_pos = getEnemyTargetField454(mActor);
            if (is_in_camera_view)
                child->setDynamicParam(target_pos, "TargetPos");
            else
                child->setDynamicParam(target_pos + mOutScreenAttackOffset, "TargetPos");
        }
    } else {
        ShootingEnemyBattle::calc_();
    }
    child->setDynamicParam(getEnemyTargetVelocity(mActor), "TargetVel");
}

bool OctarockBattle::canAttack() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy->getPartLink(mVacuumPartsKey_s).hasProc()) {
        auto& link = enemy->getPartLink(mShootActorKey_s);
        if (!link.hasProc())
            return false;
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);
        if (!accessor.isStateSleep())
            return false;
    }

    if (!mActor->getConnectedCalcChild())
        return false;

    const s32 target_state = enemy->getTargetInfo().state;
    if (target_state != 2 && target_state != 5 && !*mIsLostAttack_s)
        return false;

    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    const f32 sq_distance = (pos - getEnemyTargetPos(mActor)).squaredLength();
    if (!(sq_distance >= sead::Mathf::square(*mAttackDistMin_s)))
        return false;

    if (*mIsAttackOnlyOutScreen_s &&
        ksys::cam::isSphereInCameraFrustum(pos, *mActorDisplayRadius_s)) {
        return false;
    }

    return isTargetInAttackAngle() && tryStartGlobalNoAtkTime();
}

bool OctarockBattle::isOutOfCameraView() {
    if (*mIsHideMode_s)
        return true;
    return ShootingEnemyBattle::isOutOfCameraView();
}

void OctarockBattle::loadParams_() {
    ShootingEnemyBattle::loadParams_();
    getStaticParam(&mActorDisplayRadius_s, "ActorDisplayRadius");
    getStaticParam(&mAttackDistMin_s, "AttackDistMin");
    getStaticParam(&mIsAttackOnlyOutScreen_s, "IsAttackOnlyOutScreen");
    getStaticParam(&mIsHideMode_s, "IsHideMode");
    getStaticParam(&mIsFirstAttackIntervalZero_s, "IsFirstAttackIntervalZero");
    getStaticParam(&mIsLostAttack_s, "IsLostAttack");
    getStaticParam(&mShootActorKey_s, "ShootActorKey");
    getStaticParam(&mVacuumPartsKey_s, "VacuumPartsKey");
}

}  // namespace uking::ai
