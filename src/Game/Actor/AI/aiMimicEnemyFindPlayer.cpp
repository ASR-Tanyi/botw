#include "Game/Actor/AI/aiMimicEnemyFindPlayer.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

static sead::Vector3f getUpDir(const ksys::phys::CharacterController* controller) {
    sead::Vector3f up = -controller->getGravity();
    const f32 length = up.normalize();
    if (length < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    return up;
}

MimicEnemyFindPlayer::MimicEnemyFindPlayer(const InitArg& arg) : EnemyBaseFindPlayer(arg) {}

MimicEnemyFindPlayer::~MimicEnemyFindPlayer() = default;

void MimicEnemyFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    resetLostTimer();
    changeToNotice();
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_2000000);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
}

void MimicEnemyFindPlayer::leave_() {
    EnemyBaseFindPlayer::leave_();
    clearBoneControlLookAt(mActor);
}

void MimicEnemyFindPlayer::alignRotationToGravityUp() {
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return;

    sead::Vector3f front;
    mActor->getMtx().getBase(front, 2);
    front.normalize();
    const sead::Vector3f up = getUpDir(controller);

    sead::Matrix34f mtx;
    ksys::util::makeMtxFromFrontAndUpMaybe(&mtx, front, up, sead::Vector3f::zero, false);
    controller->setRotationMaybe(mtx);
}

bool MimicEnemyFindPlayer::canAttackTarget() {
    const sead::Vector3f target_pos = getEnemyTargetPos(mActor);
    const auto& mtx = mActor->getMtx();
    if (act::getHorizontalDistance(target_pos, mtx.getTranslation()) <= *mPlayerForceFindDist_s) {
        return true;
    }
    return EnemyBaseFindPlayer::canAttackTarget();
}

void MimicEnemyFindPlayer::calc_() {
    const sead::Vector3f attention_pos = getEnemyTargetAttentionPos(mActor);
    setBoneControlLookAtPos(mActor, attention_pos);

    auto* child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("戦闘")) {
        setFinished();
        return;
    }

    if (getCurrentChild()->isChangeable() && isCurrentChild("気づき")) {
        if (!hasEnemyTarget(mActor)) {
            setFailed();
            return;
        }

        if (canAttackTarget()) {
            changeToBattle();
            *mIsStartResetMimicry_a = true;
            setChemicalPowerEnabledAndResetVoltage(mActor, true);
            enableOnlyLockOnAndAutoAimAttClients(mActor);
            if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
                enemy->getFlags().reset(0x10000);
            if (auto* controller = mActor->getCharacterController())
                controller->sub_7100F62BB8();
            alignRotationToGravityUp();
            return;
        }

        mLostTimer.updateOrReset(shouldEnd());
        if (mLostTimer.timer.value <= 0.0f) {
            setFailed();
            return;
        }
    }

    getCurrentChild()->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
}

void MimicEnemyFindPlayer::loadParams_() {
    EnemyBaseFindPlayer::loadParams_();
    getStaticParam(&mPlayerForceFindDist_s, "PlayerForceFindDist");
    getAITreeVariable(&mMimicryMaterial_a, "MimicryMaterial");
    getAITreeVariable(&mIsStartResetMimicry_a, "IsStartResetMimicry");
}

}  // namespace uking::ai
