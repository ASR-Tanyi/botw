#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BeltConveyor : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BeltConveyor, ksys::act::ai::Action)
public:
    explicit BeltConveyor(const InitArg& arg);
    ~BeltConveyor() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void calcConveyorVelocity();

    f32 _1c{};
    f32 _20{};
    f32 _24{};
    f32 _28{};
    f32 _2c{};
    f32 _30{};
    f32 _34{};
    f32 _38{};
    f32 _3c{};
    f32 _40{};
    // static_param at offset 0x48
    const float* mASRate_s{};
    // static_param at offset 0x50
    const bool* mIsReverse_s{};
    // static_param at offset 0x58
    sead::SafeString mASName_s{};
    // map_unit_param at offset 0x68
    const float* mRotateSpeed_m{};
};

}  // namespace uking::action
