#include "Game/Actor/AI/aiForestGiantBattle.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

ForestGiantBattle::ForestGiantBattle(const InitArg& arg) : EnemyBattle(arg) {}

ForestGiantBattle::~ForestGiantBattle() = default;

bool ForestGiantBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void ForestGiantBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
}

void ForestGiantBattle::calc_() {
    EnemyBattle::calc_();
}

void ForestGiantBattle::leave_() {
    EnemyBattle::leave_();
}

bool ForestGiantBattle::canAttack() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    if ((pos - getEnemyTargetPos(mActor)).length() <= *mForceAttackArea_s)
        return true;
    return EnemyBattle::canAttack();
}

bool ForestGiantBattle::isTargetInAttackAngle() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy || !(enemy->getAttackTimer().value <= sead::Mathf::epsilon()))
        return false;
    return act::isPosInMtxFrontConeHorizontal(getEnemyTargetPos(mActor), mActor->getMtx(),
                                              *mAttackAngle_s);
}

void ForestGiantBattle::setAttackParams(ksys::act::ai::InlineParamPack* params) {
    if (auto* link = getEnemyTargetLink(mActor))
        params->addActor(*link, "ShootItem", -1);
    else
        params->addActor(ksys::act::gDummyProcLink, "ShootItem", -1);
}

void ForestGiantBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mForceAttackArea_s, "ForceAttackArea");
}

}  // namespace uking::ai
