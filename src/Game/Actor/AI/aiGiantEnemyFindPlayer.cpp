#include "Game/Actor/AI/aiGiantEnemyFindPlayer.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

GiantEnemyFindPlayer::GiantEnemyFindPlayer(const InitArg& arg) : EnemyBaseFindPlayer(arg) {}

GiantEnemyFindPlayer::~GiantEnemyFindPlayer() = default;

bool GiantEnemyFindPlayer::init_(sead::Heap* heap) {
    return EnemyBaseFindPlayer::init_(heap);
}

void GiantEnemyFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBaseFindPlayer::enter_(params);
}

void GiantEnemyFindPlayer::calc_() {
    EnemyBaseFindPlayer::calc_();
}

void GiantEnemyFindPlayer::leave_() {
    EnemyBaseFindPlayer::leave_();
}

bool GiantEnemyFindPlayer::canAttackTarget() {
    if (!act::isEnemyFightingMaybe(mActor, false))
        return false;
    return EnemyBaseFindPlayer::canAttackTarget();
}

bool GiantEnemyFindPlayer::isTargetReachable(bool use_weapon_range) {
    const auto& target_pos = getEnemyTargetPos(mActor);
    auto* actor = mActor;
    if (!actor)
        return false;

    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    sead::Vector3f hit_pos;
    if (use_weapon_range) {
        f32 radius = act::getWeaponAttackRange(actor, *mWeaponIdx_s);
        if (auto* character = actor->getNavMeshCharacter())
            radius = sead::Mathf::max(character->getRadius(), radius);
        if (act::checkNavMeshLineOfSight(actor, pos, target_pos, &hit_pos, radius, -1))
            return true;
    } else {
        if (act::checkNavMeshLineOfSightForActor(actor, pos, target_pos, &hit_pos, -1))
            return true;
    }
    return false;
}

bool GiantEnemyFindPlayer::isNoticePosReachableMaybe() {
    const auto& notice_pos = getEnemyNoticePos(mActor);
    auto* actor = mActor;
    if (!actor)
        return false;

    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    sead::Vector3f hit_pos;
    return act::checkNavMeshLineOfSightForActor(actor, pos, notice_pos, &hit_pos, -1);
}

void GiantEnemyFindPlayer::loadParams_() {
    EnemyBaseFindPlayer::loadParams_();
}

}  // namespace uking::ai
