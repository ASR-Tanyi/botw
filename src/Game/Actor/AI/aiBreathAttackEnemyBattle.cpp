#include "Game/Actor/AI/aiBreathAttackEnemyBattle.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::ai {

BreathAttackEnemyBattle::BreathAttackEnemyBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BreathAttackEnemyBattle::~BreathAttackEnemyBattle() = default;

bool BreathAttackEnemyBattle::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void BreathAttackEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mIsUpdateNoticeState_s) {
        auto& flags = mActor->getActorFlags2();
        flags.setDirect((flags.getDirect() & ~0x3000000) | 0x2000000);
    }
    createBreathActor();
    mBreathLink.reset();
    if (!testRootAiFlag2(ksys::act::ai::RootAiFlag2::_1) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0)) {
        resetAttackTimer();
    }
    changeToBattlePrepare();
}

void BreathAttackEnemyBattle::calc_() {
    updateBreathActorCreation();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("戦闘準備")) {
            if (getCurrentChild()->isFailed())
                setFailed();
            else if (canStartAttack())
                changeToAttack();
        } else if (isCurrentChild("戦闘攻撃")) {
            if (getCurrentChild()->isFailed()) {
                setFailed();
            } else if (*mIsEndAfterAttack_s) {
                setFinished();
            } else {
                resetAttackTimer();
                changeToBattlePrepare();
            }
            deleteBreathActor();
        }
        return;
    }

    if (getCurrentChild()->isChangeable() && isCurrentChild("戦闘準備")) {
        if (!mActor) {
            setFailed();
            return;
        }
        if (canStartAttack()) {
            changeToAttack();
            return;
        }
    }

    sead::Vector3f target_pos;
    getTargetActorPos(&target_pos);
    getCurrentChild()->setDynamicParam(target_pos, "TargetPos");
}

void BreathAttackEnemyBattle::leave_() {
    mBreathHandle.deleteProc();
    deleteBreathActor();
}

const sead::Vector3f& BreathAttackEnemyBattle::getTargetPos() {
    return getEnemyTargetPos(mActor);
}

ksys::act::BaseProcLink& BreathAttackEnemyBattle::getTargetLink() {
    if (auto* link = getEnemyTargetLink(mActor))
        return *link;
    return ksys::act::getDummyBaseProcLink();
}

void BreathAttackEnemyBattle::changeToBattlePrepare() {
    ksys::act::ai::InlineParamPack params;
    sead::Vector3f target_pos;
    getTargetActorPos(&target_pos);
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("戦闘準備", &params);
}

void BreathAttackEnemyBattle::resetAttackTimer() {
    if (auto* enemy = static_cast<act::Enemy*>(mActor))
        enemy->resetAttackTimer(*mAttackIntervalIntensity_s);
}

void BreathAttackEnemyBattle::getTargetActorPos(sead::Vector3f* pos) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&getTargetLink(), &accessor);
    accessor.getActorMtx().getTranslation(*pos);
}

inline void BreathAttackEnemyBattle::deleteBreathActor() {
    if (!*mIsDeleteBreath_s)
        return;
    auto* actor = sead::DynamicCast<ksys::act::Actor>(mBreathLink.getProc(nullptr, nullptr));
    if (actor)
        actor->deleteLater(ksys::act::BaseProc::DeleteReason::_0);
}

void BreathAttackEnemyBattle::changeToAttack() {
    prepareAttack();

    ksys::act::ai::InlineParamPack params;
    params.addPointer(&mBreathHandle, "IgniteHandle", ksys::AIDefParamType(10), -1);
    sead::Vector3f target_pos;
    target_pos.set(getTargetPos());
    params.addVec3(target_pos, "TargetPos", -1);
    mBreathLink.acquire(sead::DynamicCast<ksys::act::Actor>(mBreathHandle.getProc()), false);
    changeChild("戦闘攻撃", &params);
}

bool BreathAttackEnemyBattle::isNoAttackTimeOverMaybe() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return false;
    return enemy->getAttackTimer().value <= sead::Mathf::epsilon();
}

bool BreathAttackEnemyBattle::canStartAttack() {
    if (!isTargetInAttackAngle() || !mBreathHandle.isProcReady())
        return false;
    if (*mGlobalNoAtkTime_s < 0 || !ksys::act::isPlayerProfile(&getTargetLink()))
        return true;
    return act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().tryStartAttackInterval(
        mActor, *mGlobalNoAtkTime_s);
}

bool BreathAttackEnemyBattle::isTargetInAttackAngle() {
    sead::Vector3f target_pos;
    getTargetActorPos(&target_pos);
    return isNoAttackTimeOverMaybe() &&
           act::isPosInMtxFrontConeHorizontal(target_pos, mActor->getMtx(), *mAttackAngle_s);
}

void BreathAttackEnemyBattle::setAttackTimer(s32 time) {
    if (time < 0)
        return;
    if (auto* enemy = static_cast<act::Enemy*>(mActor))
        enemy->getAttackTimer().reset(time);
}

void BreathAttackEnemyBattle::createBreathActor() {
    auto* actor = mActor;
    ksys::act::InstParamPack params;
    params->addPosition(actor->getMtx().getTranslation());
    params->add(
        s32(actor->getParam()->getRes().mGParamList->getAttack()->mPower.ref() * *mAttackRatio_s),
        "AttackPower");
    params->add(f32(*mEnlargeTime_s), "ScaleTime");
    params->add(actor->getParam()->getRes().mGParamList->getAttack()->mRange.ref(), "Range");
    ksys::act::ActorCreator::addScale(params, *mBreathSize_s);
    ksys::act::ActorCreator::setCreatePriorityState1(params, mActor);
    ksys::act::ActorCreator::instance()->requestCreateActor(
        getBreathName().cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
        &mBreathHandle, &params, nullptr, 1);
}

void BreathAttackEnemyBattle::updateBreathActorCreation() {
    if (mBreathHandle.hasProcCreationFailed())
        mBreathHandle.deleteProcIfFailed();
    if (!mBreathHandle.isAllocatedOrFailed())
        createBreathActor();
}

void BreathAttackEnemyBattle::loadParams_() {
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mAttackAngle_s, "AttackAngle");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mBreathSize_s, "BreathSize");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
    getStaticParam(&mGlobalNoAtkTime_s, "GlobalNoAtkTime");
    getStaticParam(&mIsEndAfterAttack_s, "IsEndAfterAttack");
    getStaticParam(&mIsDeleteBreath_s, "IsDeleteBreath");
    getStaticParam(&mBreathName_s, "BreathName");
    getStaticParam(&mIsUpdateNoticeState_s, "IsUpdateNoticeState");
}

const sead::SafeString& BreathAttackEnemyBattle::getBreathName() {
    return mBreathName_s;
}

bool BreathAttackEnemyBattle::isBreathActorReady() {
    return mBreathHandle.isProcReady();
}

}  // namespace uking::ai
