#pragma once

#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SimpleLiftable : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SimpleLiftable, ksys::act::ai::Ai)
public:
    explicit SimpleLiftable(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    void calc_() override;

    virtual void resetLiftState();
    virtual void changeToInitialChild();
    virtual bool isNormalState();
    void changeToNormalChild();
    virtual void onGrabbed() {}

    inline void changeToCarriedChild();

    act::MessageReceiverGrab mGrabReceiver;
    act::MessageReceiverLifted mLiftedReceiver;
};

}  // namespace uking::ai
