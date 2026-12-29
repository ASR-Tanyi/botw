#pragma once

#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::phys {
class Constraint;
}

namespace uking::ai {

class DgnObj_DLC_CogWheel2 : public ksys::act::ai::Ai, public ksys::act::ActorBind {
    SEAD_RTTI_OVERRIDE(DgnObj_DLC_CogWheel2, ksys::act::ai::Ai)
public:
    explicit DgnObj_DLC_CogWheel2(const InitArg& arg);
    ~DgnObj_DLC_CogWheel2() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    bool handleMessage_(const ksys::Message& message) override;

    virtual void registerToGearMgr();
    virtual void unregisterFromGearMgr();
    virtual void requestRegisterToGearMgr();
    virtual void cancelGearMgrRegisterRequest();

    bool update(ksys::act::Actor* actor) override { return false; }
    bool updateAfterWorldMatrix(ksys::act::Actor* actor) override;

    // static_param at offset 0x60
    const bool* mCorrectConstraint_s{};
    // map_unit_param at offset 0x68
    const float* mGearRatio_m{};
    // map_unit_param at offset 0x70
    const bool* mRegistFromBeginning_m{};
    // map_unit_param at offset 0x78
    const bool* mJoinSystemGroup_m{};
    // aitree_variable at offset 0x80
    float* mRotationOffset_a{};
    ksys::phys::Constraint* mConstraint = nullptr;
    f32 _90[3];
    s32 _9c = 0;
};

}  // namespace uking::ai
