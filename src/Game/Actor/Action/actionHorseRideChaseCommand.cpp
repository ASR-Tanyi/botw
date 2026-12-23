#include "Game/Actor/Action/actionHorseRideChaseCommand.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

HorseRideChaseCommand::HorseRideChaseCommand(const InitArg& arg) : HorseRideSetGearCommand(arg) {}

HorseRideChaseCommand::~HorseRideChaseCommand() = default;

bool HorseRideChaseCommand::init_(sead::Heap* heap) {
    return HorseRideSetGearCommand::init_(heap);
}

void HorseRideChaseCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideSetGearCommand::enter_(params);
}

void HorseRideChaseCommand::leave_() {
    HorseRideSetGearCommand::leave_();
}

void HorseRideChaseCommand::loadParams_() {
    HorseRideSetGearCommand::loadParams_();
    getStaticParam(&mChaseKeepDist_s, "ChaseKeepDist");
}

void HorseRideChaseCommand::calc_() {
    HorseRideSetGearCommand::calc_();
}

bool HorseRideChaseCommand::sendCommand(ksys::act::Actor* horse) {
    auto* target = ai::getEnemyTargetLink(mActor);
    if (!target)
        return false;
    mChaseSender.setTarget(*target, *mChaseKeepDist_s);
    if (!mChaseSender.sendMessageToActor(horse, true))
        return false;
    return HorseRideSetGearCommand::sendCommand(horse);
}

}  // namespace uking::action
