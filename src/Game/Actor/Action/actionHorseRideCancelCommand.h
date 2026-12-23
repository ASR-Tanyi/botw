#pragma once

#include "Game/Actor/Action/actionHorseRideCommand.h"
#include "Game/Actor/Action/actionHorseRideMessageSender.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseRideCancelCommand : public HorseRideCommand {
    SEAD_RTTI_OVERRIDE(HorseRideCancelCommand, HorseRideCommand)
public:
    explicit HorseRideCancelCommand(const InitArg& arg);
    ~HorseRideCancelCommand() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool sendCommand(ksys::act::Actor* horse) override;

    MessageSenderHorseRideCancel mMessageSender{mActor};
};

}  // namespace uking::action
