#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class ForkAlwaysRotDownGr : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkAlwaysRotDownGr, ksys::act::ai::Action)
public:
    explicit ForkAlwaysRotDownGr(const InitArg& arg);
    ~ForkAlwaysRotDownGr() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mGroundRotAngle_s{};
    ksys::VFRValue _28;
    f32 _34;
    s32 _38;
    s32 _3c;
    bool _40 = true;
};

}  // namespace uking::action
