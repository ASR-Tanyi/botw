#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Behavior/behaviorGuardFrontBarrierBase.h"

namespace uking::behavior {

class GuardFrontBarrier : public GuardFrontBarrierBase {
    SEAD_RTTI_OVERRIDE(GuardFrontBarrier, GuardFrontBarrierBase)
public:
    explicit GuardFrontBarrier(const InitArg& arg);
    ~GuardFrontBarrier() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    virtual void calcBarrierMtx(sead::Matrix34f* mtx);

protected:
    sead::SafeString mTgtName_s{};
};
KSYS_CHECK_SIZE_NX150(GuardFrontBarrier, 0x88);

}  // namespace uking::behavior
