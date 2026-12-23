#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class OctarockHideEscapeBase : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(OctarockHideEscapeBase, ksys::act::ai::Ai)
public:
    explicit OctarockHideEscapeBase(const InitArg& arg);
    ~OctarockHideEscapeBase() override;

    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    ksys::act::BaseProcLink mLinkedActor;
    ksys::Timer mTimer;
};

}  // namespace uking::ai
