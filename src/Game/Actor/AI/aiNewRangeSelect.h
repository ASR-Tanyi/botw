#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NewRangeSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NewRangeSelect, ksys::act::ai::Ai)
public:
    explicit NewRangeSelect(const InitArg& arg);
    ~NewRangeSelect() override;

    bool isFailed() const override {
        return mFlags.isOn(Flag::Failed) || getCurrentChild()->isFailed();
    }
    bool isFinished() const override {
        return mFlags.isOn(Flag::Finished) || getCurrentChild()->isFinished();
    }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    virtual f32 getRangeThreshold();
    virtual bool shouldForceNear() { return false; }
    virtual void onSelectNearMaybe() {}
    virtual void onSelectFarMaybe() {}
    virtual f32 getDistance() { return 0.0f; }
    void selectRangeChild(ksys::act::ai::InlineParamPack* params);

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const float* mFarDist_s{};
    // static_param at offset 0x48
    const bool* mIsSelectEveryFrame_s{};
};

}  // namespace uking::ai
