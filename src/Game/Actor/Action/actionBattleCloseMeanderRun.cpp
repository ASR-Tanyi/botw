#include "Game/Actor/Action/actionBattleCloseMeanderRun.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BattleCloseMeanderRun::BattleCloseMeanderRun(const InitArg& arg) : BattleCloseMoveAction(arg) {}

BattleCloseMeanderRun::~BattleCloseMeanderRun() = default;

void BattleCloseMeanderRun::enter_(ksys::act::ai::InlineParamPack* params) {
    BattleCloseMoveAction::enter_(params);
}

void BattleCloseMeanderRun::loadParams_() {
    AvoidingCloseMoveActionBase::loadParams_();
    getStaticParam(&mMeanderWidth_s, "MeanderWidth");
    getStaticParam(&mMeanderSpeed_s, "MeanderSpeed");
    getStaticParam(&mJumpUpSpeedReduceRatio_s, "JumpUpSpeedReduceRatio");
}

void BattleCloseMeanderRun::calc_() {
    BattleCloseMoveAction::calc_();
    if (!(*mJumpUpSpeedReduceRatio_s < 1.0f))
        return;
    if (auto* controller = mActor->getCharacterController())
        act::dampCharacterUpwardVelocity(controller, *mJumpUpSpeedReduceRatio_s);
}

f32 BattleCloseMeanderRun::getSpeed() const {
    if (_fa)
        return _cc;
    return *mSpeed_s;
}

void BattleCloseMeanderRun::playRunAS() {
    playAS("Run", true, 0, 0, -1.0f);
}

}  // namespace uking::action
