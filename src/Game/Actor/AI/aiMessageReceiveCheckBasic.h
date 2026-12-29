#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class MessageReceiveCheckBasic : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(MessageReceiveCheckBasic, ksys::act::ai::Ai)
public:
    explicit MessageReceiveCheckBasic(const InitArg& arg);
    ~MessageReceiveCheckBasic() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    bool mIsMessageReceived = false;
};

}  // namespace uking::ai
