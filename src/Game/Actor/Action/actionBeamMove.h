#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::act {
struct AttackInfo;
}

namespace uking::action {

class BeamMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BeamMove, ksys::act::ai::Action)
public:
    explicit BeamMove(const InitArg& arg);
    ~BeamMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual bool shouldReflect(act::AttackInfo* info);
    virtual void reflect(act::AttackInfo* info);
    virtual bool shouldDeflect(act::AttackInfo* info);
    virtual void getReflectDir(sead::Vector3f* dir);
    virtual void stopAtHitPos(act::AttackInfo* info);
    virtual f32 getReflectSpeedScale();
    virtual bool checkRayCastHitAndStop();
    virtual bool rayCastMoveSegment(sead::Vector3f* hit_pos);
    virtual void initMoveDirAndSpeed();
    virtual s32 getAttackPower();
    virtual s32 getAttackPowerForPlayer();
    virtual s32 getAttackAttr();
    void setBeamLinearVelocity();

    // static_param at offset 0x20
    const int* mAtMinDamage_s{};
    // static_param at offset 0x28
    const int* mShieldDamage_s{};
    // static_param at offset 0x30
    const float* mForceExplodeFrame_s{};
    // aitree_variable at offset 0x38
    bool* mIsReflectThrownBullet_a{};
    sead::Vector3f mMoveDir = sead::Vector3f::ez;
    f32 mMoveSpeed{};
    ksys::phys::RigidBody* mMainBody{};
    ksys::phys::RigidBody* mAtkBody{};
    ksys::phys::RigidBody* mAtkExplodeBody{};
    bool _68{};
    bool _69{};
    bool _6a{};
    bool _6b{};
    s32 _6c{};
};

}  // namespace uking::action
