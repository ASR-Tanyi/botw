#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace xlink2 {
class HandleSLink;
}

namespace uking::action {

class GearRotate : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GearRotate, ksys::act::ai::Action)
public:
    explicit GearRotate(const InitArg& arg);
    ~GearRotate() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    void updateStopCheckAngle();

    void calc_() override;

    // static_param at offset 0x20
    const float* mStopCheckSpdRate_s{};
    // static_param at offset 0x28
    const float* mCheckSpdIdlingRate_s{};
    // static_param at offset 0x30
    const bool* mIsReverse_s{};
    // static_param at offset 0x38
    const bool* mIsTwoWayGear_s{};
    // map_unit_param at offset 0x40
    const int* mDgnRotDir_m{};
    // map_unit_param at offset 0x48
    const float* mRotateSpeed_m{};
    /// The side direction of the actor during the last frame.
    sead::Vector3f mPrevSideDir = sead::Vector3f::ex;
    /// The gear is considered to be stopped if it is rotated by less than this angle.
    f32 mStopCheckAngle = 0.0f;
    ksys::VFRValue mSpeed;
    f32 mTargetSpeed = 0.0f;
    xlink2::HandleSLink* mSLinkHandle = nullptr;
};

}  // namespace uking::action
