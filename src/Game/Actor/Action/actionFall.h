#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class Fall : public ActionEx {
    SEAD_RTTI_OVERRIDE(Fall, ActionEx)
public:
    explicit Fall(const InitArg& arg);
    ~Fall() override;

    bool isChangeable() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mInWaterDepth_s{};
    // static_param at offset 0x28
    sead::SafeString mASName_s{};
    ksys::VFRValue _38;
    ksys::VFRVec3f _44;
    sead::Vector3f _68;
};

}  // namespace uking::action
