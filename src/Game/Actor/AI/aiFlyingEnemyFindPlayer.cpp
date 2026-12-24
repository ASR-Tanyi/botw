#include "Game/Actor/AI/aiFlyingEnemyFindPlayer.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"

namespace uking::ai {

FlyingEnemyFindPlayer::FlyingEnemyFindPlayer(const InitArg& arg) : EnemyBaseFindPlayer(arg) {}

FlyingEnemyFindPlayer::~FlyingEnemyFindPlayer() = default;

bool FlyingEnemyFindPlayer::init_(sead::Heap* heap) {
    return EnemyBaseFindPlayer::init_(heap);
}

void FlyingEnemyFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBaseFindPlayer::enter_(params);
}

void FlyingEnemyFindPlayer::calc_() {
    EnemyBaseFindPlayer::calc_();
}

void FlyingEnemyFindPlayer::leave_() {
    EnemyBaseFindPlayer::leave_();
}

bool FlyingEnemyFindPlayer::canAttackTarget() {
    auto* actor = mActor;
    if (!actor)
        return false;

    const auto& target_pos = getEnemyTargetPos(actor);
    const f32 range = *mAttackRange_s + act::getWeaponAttackRange(actor, *mWeaponIdx_s);
    return act::isPosInConeAndUnobstructed(target_pos, actor->getMtx(), range, *mAttackVMin_s,
                                           *mAttackVMax_s, sead::Mathf::pi(), 0.8f, 1.2f) &&
           isLineOfSightClear(getEnemyTargetAttentionPos(mActor));
}

bool FlyingEnemyFindPlayer::isTargetReachable(bool use_weapon_range) {
    return isLineOfSightClear(getEnemyTargetAttentionPos(mActor));
}

bool FlyingEnemyFindPlayer::isLineOfSightClear(const sead::Vector3f& pos) {
    using ksys::phys::ContactLayer;

    auto* actor = sead::DynamicCast<act::DynamicActor>(mActor);
    if (!actor)
        return false;

    auto* target = getEnemyTargetLink(actor);
    if (!target)
        return false;

    sead::Vector3f start;
    actor->getMtx().getTranslation(start);
    start.y += 0.1f;
    const sead::Vector3f end = pos;

    ksys::phys::RayCastBodyQuery query(
        act::getActorGroupHandler(actor, ksys::phys::ContactLayerType::Entity),
        ksys::phys::GroundHit::HitAll);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(target, &accessor);
    if (auto* handler = act::getActorGroupHandler(target, ksys::phys::ContactLayerType::Entity)) {
        query.addIgnoredGroup(handler);
    }

    query.enableLayer(ContactLayer::EntityGround);
    query.enableLayer(ContactLayer::EntityGroundRough);
    query.enableLayer(ContactLayer::EntityGroundObject);
    query.enableLayer(ContactLayer::EntityGroundSmooth);
    query.enableLayer(ContactLayer::EntityObject);
    query.enableLayer(ContactLayer::EntityTree);
    query.setStartAndEnd(start, end);
    query.setNormalCheckingMode(ksys::phys::RayCast::NormalCheckingMode::_0);
    return !query.worldRayCast(ksys::phys::ContactLayerType::Entity);
}

bool FlyingEnemyFindPlayer::isNoticePosReachableMaybe() {
    sead::Vector3f pos;
    pos.set(getEnemyNoticePos(mActor));
    pos.y += 0.8f;
    return isLineOfSightClear(pos);
}

void FlyingEnemyFindPlayer::loadParams_() {
    EnemyBaseFindPlayer::loadParams_();
}

}  // namespace uking::ai
