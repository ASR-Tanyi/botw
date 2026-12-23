#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace ksys::act {
// FIXME: this is an element of the list at offset 0x8 in AwarenessInstance
struct AwarenessTargetMaybe;
}  // namespace ksys::act

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class AvoidingCloseMoveBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AvoidingCloseMoveBase, ksys::act::ai::Action)
public:
    explicit AvoidingCloseMoveBase(const InitArg& arg);
    ~AvoidingCloseMoveBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void calcAvoidNearbyActorsOffset(sead::Vector3f* offset);
    virtual ksys::act::AwarenessTargetMaybe* getNearbyActor(s32 idx) const;
    virtual bool isIgnoredNearbyActor(ksys::act::AwarenessTargetMaybe* target) const;
    virtual f32 getSpeed() const;
    virtual void applyRotationToCharacterController(const sead::Matrix34f& mtx);
    virtual bool moveCharacterController(f32 ratio, ksys::phys::CharacterController* controller,
                                         const sead::Vector3f& dir);
    virtual s32 checkNavMeshAhead(f32 distance) const;
    virtual bool isFacingUphill() const;

    // static_param at offset 0x20
    const int* mWeaponIdx_s{};
    // static_param at offset 0x28
    const float* mSpeed_s{};
    // static_param at offset 0x30
    const float* mRotSpd_s{};
    // static_param at offset 0x38
    const float* mFinRadius_s{};
    // static_param at offset 0x40
    const float* mFinRotate_s{};
    // static_param at offset 0x48
    const float* mBaseRotRatio_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    sead::Vector3f mAvoidOffset;
    sead::Matrix33f mRotMtx;
    f32 mRotSpeed{};
    ksys::Timer mTimer{0, 0};
};

}  // namespace uking::action
