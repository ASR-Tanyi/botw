#include "Game/Actor/AI/aiShootingEnemyBattle.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Camera/CameraUtil.h"

namespace uking::ai {

ShootingEnemyBattle::ShootingEnemyBattle(const InitArg& arg) : EnemyBattle(arg) {}

ShootingEnemyBattle::~ShootingEnemyBattle() = default;

bool ShootingEnemyBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void ShootingEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
    mIsInCameraView = false;
    mOutScreenAttackCount = 0;
}

void ShootingEnemyBattle::calc_() {
    if (!mIsInCameraView && !isOutOfCameraView())
        mIsInCameraView = true;

    if (!isCurrentChild("画面外攻撃")) {
        EnemyBattle::calc_();
        return;
    }

    auto* child = getCurrentChild();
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
}

void ShootingEnemyBattle::leave_() {
    EnemyBattle::leave_();
}

void ShootingEnemyBattle::changeToBattleAttack() {
    if (!mIsInCameraView && mOutScreenAttackCount < *mOutScreenAttackNum_s)
        changeToOffScreenAttack();
    else
        EnemyBattle::changeToBattleAttack();
}

void ShootingEnemyBattle::changeToOffScreenAttack() {
    calcOffScreenAttackOffset(&mOutScreenAttackOffset);
    sead::Vector3f target_pos;
    target_pos.set(getEnemyTargetField454(mActor));
    target_pos += mOutScreenAttackOffset;

    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("画面外攻撃", &params);
    ++mOutScreenAttackCount;
}

// NON_MATCHING: regalloc and the order of the floating point operations
void ShootingEnemyBattle::calcOffScreenAttackOffset(sead::Vector3f* offset) {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    sead::Vector3f dir = getEnemyTargetField454(mActor) - pos;
    dir.normalize();
    sead::Vector3f side = dir.cross(sead::Vector3f::ey);
    side.normalize();
    const f32 distance = *mOutScrnAtkOffset_s;
    const f32 sign = sead::GlobalRandom::instance()->getU32() & 2 ? 1 : -1;
    *offset = side * sign * distance;
    offset->y += *mOutScrnAtkOffsetY_s;
}

bool ShootingEnemyBattle::isOutOfCameraView() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    return !ksys::cam::isPosInCameraView(pos, 0.1f, *mOutScreenDist_s);
}

bool ShootingEnemyBattle::canAttack() {
    return isTargetInAttackAngle();
}

bool ShootingEnemyBattle::isTargetInAttackAngle() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy || !(enemy->getAttackTimer().value <= sead::Mathf::epsilon()))
        return false;
    return act::isPosInMtxFrontConeHorizontal(getEnemyTargetPos(mActor), mActor->getMtx(),
                                              *mAttackAngle_s);
}

void ShootingEnemyBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mOutScreenAttackNum_s, "OutScreenAttackNum");
    getStaticParam(&mOutScreenDist_s, "OutScreenDist");
    getStaticParam(&mOutScrnAtkOffset_s, "OutScrnAtkOffset");
    getStaticParam(&mOutScrnAtkOffsetY_s, "OutScrnAtkOffsetY");
}

}  // namespace uking::ai
