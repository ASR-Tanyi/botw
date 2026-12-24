#include "Game/Actor/AI/aiSimpleShootingEnemyFindPlayer.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace uking::ai {

SimpleShootingEnemyFindPlayer::SimpleShootingEnemyFindPlayer(const InitArg& arg)
    : EnemyBaseFindPlayer(arg) {}

SimpleShootingEnemyFindPlayer::~SimpleShootingEnemyFindPlayer() = default;

bool SimpleShootingEnemyFindPlayer::init_(sead::Heap* heap) {
    return EnemyBaseFindPlayer::init_(heap);
}

void SimpleShootingEnemyFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBaseFindPlayer::enter_(params);
}

void SimpleShootingEnemyFindPlayer::calc_() {
    EnemyBaseFindPlayer::calc_();
}

void SimpleShootingEnemyFindPlayer::leave_() {
    EnemyBaseFindPlayer::leave_();
}

bool SimpleShootingEnemyFindPlayer::canAttackTarget() {
    auto* actor = mActor;
    if (!actor)
        return false;

    const auto& target_pos = getEnemyTargetPos(actor);
    if (!act::isPosInConeAndUnobstructed(target_pos, actor->getMtx(), getAttackRange(),
                                         *mAttackVMin_s, *mAttackVMax_s, sead::Mathf::pi(),
                                         sead::Mathf::maxNumber(), 0.8f)) {
        return false;
    }

    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    return enemy && (enemy->getTargetState() == 2 || enemy->getTargetState() == 5);
}

bool SimpleShootingEnemyFindPlayer::isTargetStateLost(s32 state) {
    return !(state == 2 || state == 3 || state == 5);
}

bool SimpleShootingEnemyFindPlayer::shouldEnd() {
    const s32 state = getEnemyTargetStateMaybe(mActor);
    return EnemyBaseFindPlayer::shouldEnd() && isTargetStateLost(state);
}

f32 SimpleShootingEnemyFindPlayer::getAttackRange() {
    return *mShootBaseDist_s +
           act::getWeaponAttackRange(mActor, *mWeaponIdx_s) * *mShootDistRatio_s;
}

bool SimpleShootingEnemyFindPlayer::isTargetReachable(bool use_weapon_range) {
    auto* actor = mActor;
    if (!actor)
        return false;

    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    return act::checkNavMeshLineOfSight(actor, pos, getEnemyTargetPos(actor), nullptr) ||
           canAttackTarget();
}

bool SimpleShootingEnemyFindPlayer::isNoticePosReachableMaybe() {
    auto* actor = mActor;
    if (!actor)
        return false;

    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    const auto& notice_pos = getEnemyNoticePos(actor);
    const f32 distance = sead::Vector2f(notice_pos.x - pos.x, notice_pos.z - pos.z).length();
    if (distance >= getAttackRange())
        return false;

    return act::checkNavMeshLineOfSight(actor, pos, notice_pos, nullptr) ||
           hasLineOfSightToPos(notice_pos);
}

bool SimpleShootingEnemyFindPlayer::hasLineOfSightToPos(const sead::Vector3f& pos) {
    using ksys::phys::ContactLayer;

    auto* actor = sead::DynamicCast<act::DynamicActor>(mActor);
    if (!actor)
        return false;

    sead::Vector3f start;
    start = actor->getAwareness()->getEyePosMaybe();
    const sead::Vector3f end = pos;

    ksys::phys::RayCastBodyQuery query(
        act::getActorGroupHandler(mActor, ksys::phys::ContactLayerType::Entity),
        ksys::phys::GroundHit::HitAll);
    query.enableLayer(ContactLayer::EntityGround);
    query.enableLayer(ContactLayer::EntityGroundRough);
    query.enableLayer(ContactLayer::EntityGroundObject);
    query.enableLayer(ContactLayer::EntityGroundSmooth);
    query.enableLayer(ContactLayer::EntityObject);
    query.enableLayer(ContactLayer::EntityTree);
    query.setStartAndEnd(start, end);
    query.setNormalCheckingMode(ksys::phys::RayCast::NormalCheckingMode::_0);
    if (auto* target = getEnemyTargetLink(actor)) {
        query.addIgnoredGroup(
            act::getActorGroupHandler(target, ksys::phys::ContactLayerType::Entity));
    }
    return !query.worldRayCast(ksys::phys::ContactLayerType::Entity);
}

void SimpleShootingEnemyFindPlayer::loadParams_() {
    EnemyBaseFindPlayer::loadParams_();
    getStaticParam(&mShootBaseDist_s, "ShootBaseDist");
    getStaticParam(&mShootDistRatio_s, "ShootDistRatio");
}

}  // namespace uking::ai
