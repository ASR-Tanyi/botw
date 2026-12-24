#pragma once

#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AttackGrave : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AttackGrave, ksys::act::ai::Ai)
public:
    explicit AttackGrave(const InitArg& arg);
    ~AttackGrave() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
protected:
    act::MessageReceiverDetonateBomb _38;
    act::MessageReceiverCallCancelMaybe _70;
};

}  // namespace uking::ai
