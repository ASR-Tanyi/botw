#pragma once

#include <xlink2/xlink2Handle.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HideHover : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(HideHover, ksys::act::ai::Action)
public:
    explicit HideHover(const InitArg& arg);
    ~HideHover() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mTimer_s{};
    // static_param at offset 0x28
    const bool* mIsKeepLifeGage_s{};
    // static_param at offset 0x30
    const bool* mIsChangeable_s{};
    // static_param at offset 0x38
    sead::SafeString mEffectName_s{};
    f32 mTimer{};
    xlink2::Handle mXLinkHandle;
    void* _60{};
    s32 _68{};
    s32 _70 = 1;
    s32 _74{};
    bool _78{};
    bool _79 = true;
    bool _7a = true;
    bool _7c{};
    bool _7d{};
};

}  // namespace uking::action
