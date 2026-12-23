#pragma once

#include "Game/Actor/Behavior/behaviorOnStateXLinkCreate.h"

namespace uking::behavior {

class GuardFrontBarrierBase : public OnStateXLinkCreate {
    SEAD_RTTI_OVERRIDE(GuardFrontBarrierBase, OnStateXLinkCreate)
public:
    explicit GuardFrontBarrierBase(const InitArg& arg);
    ~GuardFrontBarrierBase() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    bool shouldEmitXLink() override;
};

}  // namespace uking::behavior
