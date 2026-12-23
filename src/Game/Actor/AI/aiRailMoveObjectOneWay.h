#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::map {
class Rail;
}  // namespace ksys::map

namespace uking::ai {

class RailMoveObjectOneWay : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RailMoveObjectOneWay, ksys::act::ai::Ai)
public:
    explicit RailMoveObjectOneWay(const InitArg& arg);
    ~RailMoveObjectOneWay() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    sead::SafeString mASKeyName_On_s{};
    // static_param at offset 0x48
    sead::SafeString mASKeyName_Off_s{};
    ksys::map::Rail* mRail = nullptr;
    s32 _60 = 0;
    f32 mPrevRailPos = 0.0f;
    f32 mRailPos = 0.0f;
    bool _6c = false;
    bool _6d = false;
    bool _6e = false;
};

}  // namespace uking::ai
