#include "Game/Actor/AI/aiStoneShootEnemyBattle.h"
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"

namespace uking::ai {

StoneShootEnemyBattle::StoneShootEnemyBattle(const InitArg& arg) : EnemyBattle(arg) {}

StoneShootEnemyBattle::~StoneShootEnemyBattle() = default;

bool StoneShootEnemyBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void StoneShootEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
    mActor->resetConnectedCalcChild(false);
    createShootActor();
}

void StoneShootEnemyBattle::calc_() {
    EnemyBattle::calc_();
    if (isCurrentChild("戦闘攻撃"))
        return;

    if (mStoneHandle.hasProcCreationFailed())
        mStoneHandle.deleteProcIfFailed();
    else if (mStoneHandle.isAllocatedOrFailed())
        return;
    createShootActor();
}

void StoneShootEnemyBattle::leave_() {
    EnemyBattle::leave_();
    mStoneHandle.deleteProc();
    mActor->resetConnectedCalcChild(false);
}

inline void StoneShootEnemyBattle::createShootActor() {
    ksys::act::InstParamPack params;
    params->addPosition(mActor->getMtx().getTranslation());
    ksys::act::ActorCreator::addScale(params,
                                      sead::GlobalRandom::instance()->getF32Range(0.8f, 1.2f));
    requestCreateShootActor(&mStoneHandle, &params);
}

void StoneShootEnemyBattle::requestCreateShootActor(ksys::act::BaseProcHandle* handle,
                                                    ksys::act::InstParamPack* params) {
    ksys::act::ActorCreator::instance()->requestCreateActor(
        mShootItemName_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), handle,
        params, nullptr, 1);
}

void StoneShootEnemyBattle::setAttackParams(ksys::act::ai::InlineParamPack* params) {
    params->addPointer(&mStoneHandle, "IgniteHandle", ksys::AIDefParamType::BaseProcHandle, -1);
}

bool StoneShootEnemyBattle::isReadyToAttack() {
    return mStoneHandle.isProcReady();
}

void StoneShootEnemyBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mShootItemName_s, "ShootItemName");
}

}  // namespace uking::ai
