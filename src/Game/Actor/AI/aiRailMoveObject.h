#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RailMoveObject : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RailMoveObject, ksys::act::ai::Ai)
public:
    explicit RailMoveObject(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    sead::SafeString mASKeyName_On_s{};
    // static_param at offset 0x48
    sead::SafeString mASKeyName_Off_s{};
    // map_unit_param at offset 0x58
    const float* mRailMoveSpeed_m{};
    void* _60 = nullptr;
    s32 _68 = 0;
    f32 _6c = 0.0f;
    f32 _70 = 0.0f;
    s8 _74 = -1;
};

}  // namespace uking::ai
