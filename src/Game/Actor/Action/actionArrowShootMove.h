#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace ksys::phys {
class RigidBody;
}

namespace uking::action {

class ArrowShootMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ArrowShootMove, ksys::act::ai::Action)
public:
    explicit ArrowShootMove(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual f32 getStickOffset();
    virtual void updateMove();
    virtual bool checkHit(sead::Vector3f* hit_pos, bool* x, bool* y, sead::Vector3f* z);
    virtual bool isSpecialHitActor(const ksys::act::ActorLinkConstDataAccess& accessor);
    virtual void onHitSpecialActor(bool* x, const ksys::act::ActorLinkConstDataAccess& accessor);
    virtual void updateVelocity();
    virtual bool alignRotationToVelocity();
    virtual void calcAimDir(sead::Vector3f* dir);
    virtual bool shouldStartFall();
    virtual f32 getRayCastExtraDist();
    virtual void onStick();
    void initShoot();
    void requestHitReactionFromAttackInfo();

    // dynamic_param at offset 0x20
    bool* mIsShootByPlayer_d{};
    // dynamic_param at offset 0x28
    sead::Vector3f* mFirstSpeed_d{};
    // dynamic_param at offset 0x30
    float* mAccel_d{};
    // dynamic_param at offset 0x38
    float* mAimSpeed_d{};
    // dynamic_param at offset 0x40
    float* mFallAccel_d{};
    // dynamic_param at offset 0x48
    float* mFallAimSpeed_d{};
    // dynamic_param at offset 0x50
    float* mGravity_d{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x60
    float* mAtPoint_d{};
    // dynamic_param at offset 0x68
    float* mAtRange_d{};
    // dynamic_param at offset 0x70
    float* mAtImpulse_d{};
    // dynamic_param at offset 0x78
    float* mAtImpact_d{};
    // dynamic_param at offset 0x80
    sead::Vector3f* mRelativeVel_d{};
    // dynamic_param at offset 0x88
    int* mAtAttr_d{};
    // dynamic_param at offset 0x90
    int* mAtMinDamage_d{};
    // static_param at offset 0x98
    const float* mFallSpeedRatioByRange_s{};
    s32 _a0{};
    f32 _a4{};
    s32 _a8{};
    f32 _ac{};
    f32 _b0{};
    ksys::VFRValue _b4{0.0f};
    ksys::VFRVec3f _c0;
    sead::Vector3f _e4{0, 0, 0};
    f32 _f0{};
    f32 _f4{};
    f32 _f8{};
    f32 _fc{};
    s32 _100{};
    f32 _104{};
    f32 _108{};
    f32 _10c{};
    f32 _110{};
    f32 _114{};
    f32 _118{};
    sead::Vector3f _11c{0, 0, 0};
    f32 _128{};
    f32 _12c{};
    f32 _130{};
    ksys::phys::RigidBody* mAtkBody{};
    s8 _140 = -1;
    s32 _144{};
    bool _148{};
    bool _149{};
    bool _14a{};
};

}  // namespace uking::action
