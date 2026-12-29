#pragma once

#include "Game/Actor/actMessageReceiver.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GuardianMiniBlownOff : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GuardianMiniBlownOff, ksys::act::ai::Ai)
public:
    explicit GuardianMiniBlownOff(const InitArg& arg);
    ~GuardianMiniBlownOff() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    /// Sends the direction of the rotation to the actor itself.
    void startBlowOffSpin(f32 speed_ratio);

    // static_param at offset 0x38
    const float* mRotNeckAngle_s{};
    // static_param at offset 0x40
    const float* mRotNeckSpeed_s{};
    act::MessageSenderBlowOffSpin* mMessageSender = nullptr;
    act::MessageReceiverBlowOffSpin mMessageReceiver;
};

}  // namespace uking::ai
