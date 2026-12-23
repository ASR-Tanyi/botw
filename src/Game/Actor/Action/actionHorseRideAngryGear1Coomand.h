#pragma once

#include "Game/Actor/Action/actionHorseRideCommand.h"
#include "Game/Actor/Action/actionHorseRideMessageSender.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseRideAngryGear1Coomand : public HorseRideCommand {
    SEAD_RTTI_OVERRIDE(HorseRideAngryGear1Coomand, HorseRideCommand)
public:
    explicit HorseRideAngryGear1Coomand(const InitArg& arg);
    ~HorseRideAngryGear1Coomand() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool sendCommand(ksys::act::Actor* horse) override;

    MessageSenderHorseRideAngryGear1 mMessageSender{mActor};
};

}  // namespace uking::action
