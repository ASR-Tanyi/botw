#include "Game/Actor/AI/aiGolemFireREnemyBattle.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

GolemFireREnemyBattle::GolemFireREnemyBattle(const InitArg& arg) : EnemyBattle(arg) {}

GolemFireREnemyBattle::~GolemFireREnemyBattle() = default;

bool GolemFireREnemyBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void GolemFireREnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
}

void GolemFireREnemyBattle::leave_() {
    EnemyBattle::leave_();
}

void GolemFireREnemyBattle::calc_() {
    EnemyBattle::calc_();
    mPlayerRecoverFromFallTimer.update();

    ksys::act::ActorLinkConstDataAccess player;
    act::PlayerInfo::acquirePlayer(&player);
    if (player.hasProc() && act::PlayerBase::x_9(player) != -1) {
        const f32 time = *mPlayerRecoverFromFallFrames_s;
        mPlayerRecoverFromFallTimer.value = time;
        mPlayerRecoverFromFallTimer.previous_value = time;
    }
}

bool GolemFireREnemyBattle::shouldWaitBeforeAttack() {
    return !(mPlayerRecoverFromFallTimer.value <= sead::Mathf::epsilon());
}

void GolemFireREnemyBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mPlayerRecoverFromFallFrames_s, "PlayerRecoverFromFallFrames");
}

}  // namespace uking::ai
