#include "Game/Actor/AI/aiEnemyHideShootingBattle.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyHideShootingBattle::EnemyHideShootingBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyHideShootingBattle::~EnemyHideShootingBattle() = default;

void EnemyHideShootingBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack child_params;
    const sead::Vector3f pos = *mTargetPos_d;
    child_params.addVec3(pos, "TargetPos", -1);
    changeChild("隠れる", &child_params);
}

void EnemyHideShootingBattle::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyHideShootingBattle::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
