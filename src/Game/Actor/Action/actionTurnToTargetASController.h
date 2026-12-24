#pragma once

#include "Game/Actor/Action/actionASController.h"

namespace ksys::act {
class Actor;
}

namespace uking::action {

/// Turns an actor to a target while the animation has an event for that.
class TurnToTargetASController : public ASController {
    SEAD_RTTI_OVERRIDE(TurnToTargetASController, ASController)
public:
    explicit TurnToTargetASController(ksys::act::ai::ActionBase* action);

    void enter(ksys::act::ai::InlineParamPack* params) override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    virtual void getTargetPos(sead::Vector3f* pos) {}
    virtual void dampActorVelocityExceptVertical();
    virtual void rotateActorToFaceTargetAroundGravity(f32 duration, ksys::act::Actor* actor);
    virtual void rotateActorTowardsTargetUntilOvershootMaybe();

    const f32* mAngSpd_s{};
    const bool* mIsJumpType_s{};
    sead::SafeString _28;
    sead::Vector3f mRotAxis = sead::Vector3f::ey;
    sead::Vector3f _44{0, 0, 0};
    f32 mTime = 0;
    f32 mRatio = 0;
    bool mHasOvershot = false;
};
KSYS_CHECK_SIZE_NX150(TurnToTargetASController, 0x60);

}  // namespace uking::action
