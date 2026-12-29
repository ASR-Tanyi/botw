#pragma once

#include "Game/Actor/actMessageReceiver.h"
#include "Game/Actor/actTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AssassinMiddleAzitoNoMemberDemo : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AssassinMiddleAzitoNoMemberDemo, ksys::act::ai::Ai)
public:
    explicit AssassinMiddleAzitoNoMemberDemo(const InitArg& arg);
    ~AssassinMiddleAzitoNoMemberDemo() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    void calc_() override;
    void changeToNoticeChild();

    // static_param at offset 0x38
    const int* mDelayTimeMin_s{};
    // static_param at offset 0x40
    const int* mDelayTimeMax_s{};
    act::MessageReceiverEnemyNotice mNoticeReceiver;
    act::RandomTimer mDelayTimer;
    bool mIsNoticed = false;
    f32 _d0 = 0.0f;
};

}  // namespace uking::ai
