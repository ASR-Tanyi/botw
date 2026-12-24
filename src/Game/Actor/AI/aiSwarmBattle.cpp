#include "Game/Actor/AI/aiSwarmBattle.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Camera/CameraUtil.h"
#include "KingSystem/Physics/System/physRayCast.h"

namespace uking::ai {

SwarmBattle::SwarmBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SwarmBattle::~SwarmBattle() = default;

bool SwarmBattle::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SwarmBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2(0x2000000));
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2(0x1000000));
    mCounter = 0;
    resetAttackTimer();
    changeToBattlePrepare();
}

void SwarmBattle::leave_() {
    ksys::act::ai::Ai::leave_();
}

inline void SwarmBattle::resetAttackTimer() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->resetAttackTimer(*mAttackIntervalIntensity_s);
}

inline void SwarmBattle::changeToBattlePrepare() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("戦闘準備", &params);
}

inline void SwarmBattle::changeToBattleAttack() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("戦闘攻撃", &params);
}

void SwarmBattle::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("戦闘準備")) {
            if (child->isFinished())
                changeToBattleAttack();
            else
                setFailed();
        } else if (isCurrentChild("戦闘攻撃")) {
            resetAttackTimer();
            if (child->isFinished()) {
                mCounter = 0;
                changeToBattlePrepare();
            } else {
                ++mCounter;
                changeToRapidAscend();
            }
        } else if (isCurrentChild("急上昇")) {
            if (child->isFinished())
                changeToBattlePrepare();
            else
                changeToAscendFailed();
        } else if (isCurrentChild("上昇失敗")) {
            changeToBattlePrepare();
        }
        return;
    }

    if (!child->isChangeable())
        return;

    if (isCurrentChild("戦闘攻撃") || isCurrentChild("戦闘準備"))
        child->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");

    if (mCounter > 10) {
        setFailed();
        return;
    }

    if (isCurrentChild("戦闘準備") && canStartAttackOnTarget())
        changeToBattleAttack();
}

void SwarmBattle::changeToRapidAscend() {
    auto* actor = mActor;
    sead::Vector3f front;
    actor->getMtx().getBase(front, 2);
    front.y = 0;
    const f32 length = front.length();
    if (length > 0)
        front *= 0.1f / length;

    sead::Vector3f target_pos;
    target_pos.setAdd(front, actor->getMtx().getTranslation());
    target_pos.y += *mFailedRiseHeight_s;

    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("急上昇", &params);
}

// NON_MATCHING: the target position is calculated in a different order
void SwarmBattle::changeToAscendFailed() {
    auto* actor = mActor;
    sead::Vector3f front;
    actor->getMtx().getBase(front, 2);
    front.y = 0;
    front.normalize();

    const sead::Vector3f target_pos =
        actor->getMtx().getTranslation() + front * *mRiseFailedMoveDist_s;

    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("上昇失敗", &params);
}

bool SwarmBattle::canStartAttackOnTarget() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy || !(enemy->getAttackTimer().value <= sead::Mathf::epsilon()))
        return false;

    if (isEnemyTargetPlayer(mActor)) {
        const auto* actor = mActor;
        const auto* unk = actor->get598();
        const s32 state = unk->_1c;
        if (!(state == 1 || state == 0))
            return false;
        if (!ksys::cam::isSphereInCameraFrustum(actor->getMtx().getTranslation(), 3.0f))
            return false;
    }

    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    return !act::rayCastGroundObjectRope(pos, getEnemyTargetField454(mActor), 0,
                                         ksys::phys::RayCast::NormalCheckingMode(0), mActor,
                                         nullptr, nullptr, nullptr);
}

void SwarmBattle::loadParams_() {
    getStaticParam(&mFailedRiseHeight_s, "FailedRiseHeight");
    getStaticParam(&mRiseFailedMoveDist_s, "RiseFailedMoveDist");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
}

bool SwarmBattle::isFailed() const {
    return mFlags.isOn(Flag::Failed) ||
           (isCurrentChild("戦闘準備") && getCurrentChild()->isFailed());
}

}  // namespace uking::ai
