#include "Game/Actor/Action/actionHorseRideTurnCommand.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

HorseRideTurnCommand::HorseRideTurnCommand(const InitArg& arg) : HorseRideCommand(arg) {}

HorseRideTurnCommand::~HorseRideTurnCommand() = default;

bool HorseRideTurnCommand::init_(sead::Heap* heap) {
    return HorseRideCommand::init_(heap);
}

void HorseRideTurnCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideCommand::enter_(params);
}

void HorseRideTurnCommand::leave_() {
    HorseRideCommand::leave_();
}

void HorseRideTurnCommand::loadParams_() {
    HorseRideCommand::loadParams_();
}

void HorseRideTurnCommand::calc_() {
    HorseRideCommand::calc_();
}

bool HorseRideTurnCommand::sendCommand(ksys::act::Actor* horse) {
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    sead::Vector3f dir = *mTargetPos_d - pos;
    dir.normalize();
    mMessageSender.mPayload.set(dir);
    return mMessageSender.sendMessageToActor(horse, true);
}

}  // namespace uking::action
