#pragma once

#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SimpleLiftableDLC : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SimpleLiftableDLC, ksys::act::ai::Ai)
public:
    explicit SimpleLiftableDLC(const InitArg& arg);
    ~SimpleLiftableDLC() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    void calc_() override;
    void changeToCarryStateChild();
    inline void changeToCarriedChild();
    void updateGrabAttClient();

    // static_param at offset 0x38
    const float* mScaleToLiftUp_s{};
    act::MessageReceiverGrab mGrabReceiver;
    act::MessageReceiverLifted mLiftedReceiver;
    /// Whether the actor is small enough to be lifted.
    bool mIsLiftable = false;
    bool mIsDebugDrawEnabled = false;
};

}  // namespace uking::ai
