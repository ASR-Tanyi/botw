#pragma once

#include "Game/Actor/Action/actionHorseRideMessageSender.h"
#include "Game/Actor/Action/actionHorseRideSetGearCommand.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseRideMoveToCommand : public HorseRideSetGearCommand {
    SEAD_RTTI_OVERRIDE(HorseRideMoveToCommand, HorseRideSetGearCommand)
public:
    explicit HorseRideMoveToCommand(const InitArg& arg);
    ~HorseRideMoveToCommand() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool sendCommand(ksys::act::Actor* horse) override;

    MessageSenderHorseRideMoveTo mMoveToSender{mActor};
};

}  // namespace uking::action
