#include "Game/Actor/AI/aiForestGiantStoneShootBattle.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

ForestGiantStoneShootBattle::ForestGiantStoneShootBattle(const InitArg& arg)
    : StoneShootEnemyBattle(arg) {}

ForestGiantStoneShootBattle::~ForestGiantStoneShootBattle() = default;

bool ForestGiantStoneShootBattle::init_(sead::Heap* heap) {
    return StoneShootEnemyBattle::init_(heap);
}

void ForestGiantStoneShootBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    StoneShootEnemyBattle::enter_(params);
}

void ForestGiantStoneShootBattle::leave_() {
    StoneShootEnemyBattle::leave_();
}

void ForestGiantStoneShootBattle::calc_() {
    if (isCurrentChild("戦闘準備") && getCurrentChild()->isChangeable()) {
        sead::Vector3f pos;
        mActor->getMtx().getTranslation(pos);
        if ((pos - getEnemyTargetPos(mActor)).length() <= *mForceAttackArea_s) {
            ksys::act::ai::InlineParamPack params;
            params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("近接攻撃", &params);
            return;
        }
    }

    if (isCurrentChild("近接攻撃")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            if (getCurrentChild()->isFailed()) {
                setFailed();
            } else {
                resetAttackIntervalTimer();
                changeToBattlePrepare();
            }
            return;
        }
    }
    StoneShootEnemyBattle::calc_();
}

void ForestGiantStoneShootBattle::requestCreateShootActor(ksys::act::BaseProcHandle* handle,
                                                          ksys::act::InstParamPack* params) {
    const f32 value = sead::GlobalRandom::instance()->getF32() * 100.0f;
    if (value < *mShootItemRate1_s) {
        ksys::act::ActorCreator::instance()->requestCreateActor(
            mShootItemName_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
            handle, params, nullptr, 1);
    } else {
        ksys::act::ActorCreator::instance()->requestCreateActor(
            mShootItemName2_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
            handle, params, nullptr, 1);
    }
}

bool ForestGiantStoneShootBattle::isReadyToAttack() {
    return true;
}

void ForestGiantStoneShootBattle::loadParams_() {
    StoneShootEnemyBattle::loadParams_();
    getStaticParam(&mShootItemRate1_s, "ShootItemRate1");
    getStaticParam(&mForceAttackArea_s, "ForceAttackArea");
    getStaticParam(&mShootItemName2_s, "ShootItemName2");
}

}  // namespace uking::ai
