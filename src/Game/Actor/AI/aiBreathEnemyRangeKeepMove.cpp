#include "Game/Actor/AI/aiBreathEnemyRangeKeepMove.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

BreathEnemyRangeKeepMove::BreathEnemyRangeKeepMove(const InitArg& arg) : EnemyRangeKeepMove(arg) {}

BreathEnemyRangeKeepMove::~BreathEnemyRangeKeepMove() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->removePart(mBreathName_s.cstr());
}

bool BreathEnemyRangeKeepMove::init_(sead::Heap* heap) {
    if (!EnemyRangeKeepMove::init_(heap))
        return false;
    return createBreathActor(heap);
}

// NON_MATCHING: the original keeps the null check of the enemy separately from the pointer
bool BreathEnemyRangeKeepMove::createBreathActor(sead::Heap* heap) {
    auto* actor = mActor;
    if (!actor)
        return false;

    auto* creator = ksys::act::ActorCreator::instance();
    if (creator && creator->areSpawnsBlocked())
        return true;

    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (enemy && enemy->getPartLink(mBreathName_s.cstr()).hasProc())
        return true;

    ksys::act::InstParamPack params;
    params->addPosition(actor->getMtx().getTranslation());
    params->add(
        s32(actor->getParam()->getRes().mGParamList->getAttack()->mPower.ref() * *mAttackRatio_s),
        "AttackPower");
    params->add(f32(*mEnlargeTime_s), "ScaleTime");
    params->add(actor->getParam()->getRes().mGParamList->getAttack()->mRange.ref(), "Range");
    ksys::act::ActorCreator::addScale(params, *mBreathSize_s);
    ksys::act::ActorCreator::setCreatePriorityState1(params, actor);

    auto* breath_actor =
        sead::DynamicCast<ksys::act::Actor>(ksys::act::ActorCreator::instance()->createActor(
            mBreathName_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params,
            true, false));
    const bool can_add_part = enemy && breath_actor;
    if (can_add_part && enemy->addPart(mBreathName_s.cstr(), heap)) {
        enemy->setPartActor(mBreathName_s.cstr(), breath_actor);
        return true;
    }
    return false;
}

void BreathEnemyRangeKeepMove::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyRangeKeepMove::enter_(params);
    mIsBreathInterrupted = false;
    mLoopTimer.reset(0);
    changeChild("ブレス開始");
}

void BreathEnemyRangeKeepMove::calc_() {
    if (isCurrentChild("ブレス開始")) {
        auto* as_list = mActor->getASList();
        if (as_list && as_list->checkEvent(0x47, nullptr, 0, 0,
                                           &ksys::as::ASPlayer::checkTriggerEvent, true)) {
            attachBreathActor();
            return;
        }
    }

    auto* child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("ブレス開始")) {
        mLoopTimer.reset(*mLoopTime_s);
        changeToBattleStandby();
        return;
    }

    child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("ブレス終了")) {
        setFinished();
        return;
    }

    if (isCurrentChild("ブレス開始") || isCurrentChild("ブレス終了"))
        return;

    mLoopTimer.update();
    if (shouldEndBreath()) {
        sleepBreathActor();
        mIsBreathInterrupted = false;
        changeChild("ブレス終了");
        return;
    }

    EnemyRangeKeepMove::calc_();
}

inline bool BreathEnemyRangeKeepMove::shouldEndBreath() const {
    auto* actor = mActor;
    if (!actor)
        return false;
    if (mIsBreathInterrupted)
        return true;
    const f32 timer = mLoopTimer.value;
    if (s32(*mLoopTime_s - timer) < *mBreathMinTime_s)
        return false;
    if (mLoopTimer.value <= sead::Mathf::epsilon())
        return true;

    const sead::Vector3f pos = actor->getMtx().getTranslation();
    const auto& target_pos = getEnemyTargetPos(actor);
    const sead::Vector2f diff{pos.x - target_pos.x, pos.z - target_pos.z};
    return diff.length() >= *mBreathEndDist_s;
}

void BreathEnemyRangeKeepMove::leave_() {
    EnemyRangeKeepMove::leave_();
    sleepBreathActor();
}

void BreathEnemyRangeKeepMove::sleepBreathActor() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return;

    auto& link = enemy->getPartLink(mBreathName_s.cstr());
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);
    accessor.sleep(ksys::act::BaseProc::SleepWakeReason::_0);
}

void BreathEnemyRangeKeepMove::loadParams_() {
    EnemyRangeKeepMove::loadParams_();
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mBreathSize_s, "BreathSize");
    getStaticParam(&mBreathName_s, "BreathName");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getStaticParam(&mLoopTime_s, "LoopTime");
    getStaticParam(&mBreathEndDist_s, "BreathEndDist");
    getStaticParam(&mBreathMinTime_s, "BreathMinTime");
}

bool BreathEnemyRangeKeepMove::isBreathActorActive() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return false;

    auto& link = enemy->getPartLink(mBreathName_s.cstr());
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);
    return accessor.isStateCalc();
}

bool BreathEnemyRangeKeepMove::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x3000003) && isBreathActorActive()) {
        sleepBreathActor();
        mIsBreathInterrupted = true;
    }
    return false;
}

}  // namespace uking::ai
