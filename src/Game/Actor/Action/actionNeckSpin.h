#pragma once

#include "Game/Actor/Action/actionStopASPlay.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class NeckSpin : public StopASPlay {
    SEAD_RTTI_OVERRIDE(NeckSpin, StopASPlay)
public:
    explicit NeckSpin(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual f32 getSpinSpeed() const { return _58.mean; }
    virtual void updateNeckSpin();

    // static_param at offset 0x48
    const float* mSpinSpeed_s{};
    // static_param at offset 0x50
    const float* mNeckUDAngle_s{};
    ksys::VFRValue _58;
    f32 _64 = 0;
};

}  // namespace uking::action
