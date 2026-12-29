#pragma once

#include "Game/Actor/actAttentionBinder.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NewMannequinRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NewMannequinRoot, ksys::act::ai::Ai)
public:
    explicit NewMannequinRoot(const InitArg& arg);
    ~NewMannequinRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    void calc_() override;

    // map_unit_param at offset 0x38
    const int* mArmorDyeColor_m{};
    // map_unit_param at offset 0x40
    const int* mShopSellType_m{};
    act::RearmingAttentionBinder mAttentionBinder{u32(ksys::act::AttActionCode::Dummy)};
};

}  // namespace uking::ai
