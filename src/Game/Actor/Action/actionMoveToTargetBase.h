#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class MoveToTargetBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(MoveToTargetBase, ksys::act::ai::Action)
public:
    explicit MoveToTargetBase(const InitArg& arg);
    ~MoveToTargetBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual bool advancePosTowardTarget(sead::Vector3f* pos, const sead::Vector3f& target_pos);
    virtual f32 getMoveSpeed() const = 0;

    // dynamic_param at offset 0x20
    sead::Vector3f* mDynTargetPos_d{};
    // dynamic_param at offset 0x28
    sead::Vector3f* mDynStartPos_d{};
    sead::Vector3f mPos = sead::Vector3f::zero;
};

}  // namespace uking::action
