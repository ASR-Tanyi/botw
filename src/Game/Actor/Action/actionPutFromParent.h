#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class PutFromParent : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(PutFromParent, ksys::act::ai::Action)
public:
    explicit PutFromParent(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mTimer_s{};
    // static_param at offset 0x28
    sead::SafeString mHoldOffXLinkKey_s{};
    ksys::act::ModelBindInfo mModelBindInfo;
    ksys::Timer _d8;
    bool _e4 = false;
    bool _e5 = false;
    bool _e6 = false;
    f32 _e8 = -1.0f;
    f32 _ec = 0;
    f32 _f0 = 0;
    f32 _f4 = 0;
    bool _f8 = false;
};

}  // namespace uking::action
