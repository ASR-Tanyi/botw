#include "Game/Actor/AI/aiEnemyBattleWithAreaCheck.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

EnemyBattleWithAreaCheck::EnemyBattleWithAreaCheck(const InitArg& arg) : EnemyBattle(arg) {}

EnemyBattleWithAreaCheck::~EnemyBattleWithAreaCheck() = default;

bool EnemyBattleWithAreaCheck::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void EnemyBattleWithAreaCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
}

void EnemyBattleWithAreaCheck::calc_() {
    EnemyBattle::calc_();
}

void EnemyBattleWithAreaCheck::leave_() {
    EnemyBattle::leave_();
}

bool EnemyBattleWithAreaCheck::isTargetInAttackAngle() {
    if (!EnemyBattle::isTargetInAttackAngle())
        return false;

    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    const auto& target_pos = getEnemyTargetPos(mActor);
    const f32 height = target_pos.y - pos.y;
    if (!(*mAttackVMin_s <= height) || !(height <= *mAttackVMax_s))
        return false;

    const f32 range = *mAttackFar_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
    const f32 dx = target_pos.x - pos.x;
    const f32 dz = target_pos.z - pos.z;
    return dx * dx + dz * dz <= range * range;
}

void EnemyBattleWithAreaCheck::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackVMin_s, "AttackVMin");
    getStaticParam(&mAttackVMax_s, "AttackVMax");
    getStaticParam(&mAttackFar_s, "AttackFar");
}

}  // namespace uking::ai
