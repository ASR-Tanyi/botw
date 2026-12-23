#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

class MoveHomePosBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(MoveHomePosBase, ksys::act::ai::Action)
public:
    explicit MoveHomePosBase(const InitArg& arg);
    ~MoveHomePosBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual ksys::phys::RigidBody* getMainBody() const;

    // static_param at offset 0x20
    const bool* mIsReturn_s{};
    // dynamic_param at offset 0x28
    float* mDynMoveDis_d{};
    // dynamic_param at offset 0x30
    float* mDynMoveSpeed_d{};
    sead::Vector3f mStartOffset = sead::Vector3f::zero;
    sead::Vector3f mEndOffset = sead::Vector3f::zero;
};

}  // namespace uking::action
