#include "Game/Actor/Action/actionHorseRideChargeCommand.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

HorseRideChargeCommand::HorseRideChargeCommand(const InitArg& arg) : HorseRideSetGearCommand(arg) {}

HorseRideChargeCommand::~HorseRideChargeCommand() = default;

bool HorseRideChargeCommand::init_(sead::Heap* heap) {
    return HorseRideSetGearCommand::init_(heap);
}

void HorseRideChargeCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideSetGearCommand::enter_(params);
}

void HorseRideChargeCommand::leave_() {
    HorseRideSetGearCommand::leave_();
}

void HorseRideChargeCommand::loadParams_() {
    HorseRideSetGearCommand::loadParams_();
}

void HorseRideChargeCommand::calc_() {
    HorseRideSetGearCommand::calc_();
}

bool HorseRideChargeCommand::sendCommand(ksys::act::Actor* horse) {
    auto* target = ai::getEnemyTargetLink(mActor);
    if (!target)
        return false;
    mChargeSender.setTarget(*target, 0);
    if (!mChargeSender.sendMessageToActor(horse, true))
        return false;
    return HorseRideSetGearCommand::sendCommand(horse);
}

}  // namespace uking::action
