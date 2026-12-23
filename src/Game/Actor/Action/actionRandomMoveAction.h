#pragma once

#include <container/seadObjArray.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class CharacterController;
class NavMeshCharacter;
}  // namespace ksys::phys

namespace uking::action {

class RandomMoveAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(RandomMoveAction, ksys::act::ai::Action)
public:
    explicit RandomMoveAction(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual s32 collectTargetPosCandidates(sead::ObjArray<sead::Vector3f>* candidates) { return 0; }
    virtual void resumeNavMeshMove(ksys::phys::CharacterController* controller,
                                   ksys::phys::NavMeshCharacter* nav_mesh_character);

    // static_param at offset 0x20
    const bool* mIsSuccessWhenGoalReached_s{};
    sead::Vector3f _28 = sead::Vector3f::zero;
    f32 _34 = 0;
};

}  // namespace uking::action
