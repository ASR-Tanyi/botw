#pragma once

#include "Game/Actor/Action/actionASController.h"

namespace uking::action {

/// Throws the actor that is being carried when the animation has an event for that.
class ThrowASController : public ASController {
    SEAD_RTTI_OVERRIDE(ThrowASController, ASController)
public:
    explicit ThrowASController(ksys::act::ai::ActionBase* action) : ASController(action) {}

    void enter(ksys::act::ai::InlineParamPack* params) override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mShootSpd_s{};
    const f32* mShootAng_s{};
    const sead::Vector3f* mBlurMax_s{};
    sead::Vector3f* mTargetPos_d{};
};
KSYS_CHECK_SIZE_NX150(ThrowASController, 0x38);

}  // namespace uking::action
