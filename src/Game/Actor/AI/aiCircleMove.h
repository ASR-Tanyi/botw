#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CircleMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(CircleMove, ksys::act::ai::Ai)
public:
    explicit CircleMove(const InitArg& arg);
    ~CircleMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// @param pos [out] Optional.
    virtual void getCenterPos(sead::Vector3f* pos) const = 0;
    virtual void changeToMoveChild(const sead::Vector3f& pos);
    virtual void updateChildTargetPos(const sead::Vector3f& pos);
    virtual f32 getCircleRadius() const { return *mRadius_s; }
    /// @param pos [out] Optional.
    virtual void calcCirclePos(sead::Vector3f* pos, f32 angle, f32 radius) const;
    enum class RangeState {
        TooClose,
        InRange,
        TooFar,
    };

    RangeState checkRange() const;
    void advanceAngle();
    void changeToApproachChild();
    void changeToMoveAwayChild();
    /// @param keep_direction Whether the actor should keep turning around the center in the same
    /// direction.
    void moveToNextCirclePos(bool keep_direction);
    /// @param pos [out] Optional.
    void calcNearestPosOnCircle(sead::Vector3f* pos) const;
    void decideDirectionSign(f32 angle);

    // static_param at offset 0x38
    const int* mDirection_s{};
    // static_param at offset 0x40
    const float* mRadius_s{};
    // static_param at offset 0x48
    const float* mRadiusMargin_s{};
    // static_param at offset 0x50
    const float* mSpeed_s{};
    f32 mAngle = 0.0f;
    f32 mDirSign = 1.0f;
};

}  // namespace uking::ai
