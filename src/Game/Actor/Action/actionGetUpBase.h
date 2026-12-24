#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class GetUpBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GetUpBase, ksys::act::ai::Action)
public:
    explicit GetUpBase(const InitArg& arg);
    ~GetUpBase() override;

    bool isFinished() const override;
    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void applyRootOffsetVelocity(ksys::phys::CharacterController* controller);
    virtual bool checkGetUpStart();
    /// @return whether the actor is upright
    virtual bool rotateToUpright() = 0;
    virtual f32 getRotRatio();

    s32 _1c{};
    s32 _20 = -1;
    // static_param at offset 0x28
    sead::SafeString mASName_s{};
    // static_param at offset 0x38
    const sead::Vector3f* mRootOffset_s{};
    f32 _40{};
    sead::Vector3f _44;
    f32 _50;
    f32 _54;
    f32 _58;
    f32 _5c;
    f32 _60;
    f32 _64;
    ksys::Timer mTimer;
    ksys::VFRValue _74;
    bool _80{};
    sead::Vector3f _84 = sead::Vector3f::zero;
    ksys::act::BoneHandle _90;
    void* mCRBOffsetUnit{};
    // aitree_variable at offset 0x140
    void* mCRBOffsetUnit_a{};
};

}  // namespace uking::action
