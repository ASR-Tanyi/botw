#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AddBasicLinkOn : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AddBasicLinkOn, ksys::act::ai::Ai)
public:
    explicit AddBasicLinkOn(const InitArg& arg);
    ~AddBasicLinkOn() override;

    bool isFailed() const override { return getCurrentChild()->isFailed(); }
    bool isFinished() const override { return getCurrentChild()->isFinished(); }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const bool* mOnlyOne_s{};
    // static_param at offset 0x40
    const bool* mIsBroadCastOnlyOne_s{};
    act::MessageSenderDemoCall _48{mActor};
};

}  // namespace uking::ai
