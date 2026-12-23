#pragma once

#include "Game/Actor/Behavior/behaviorNeckControlBase.h"

namespace uking::behavior {

class NeckRotateToPlayer : public NeckControlBase {
    SEAD_RTTI_OVERRIDE(NeckRotateToPlayer, NeckControlBase)
public:
    explicit NeckRotateToPlayer(const InitArg& arg);
    ~NeckRotateToPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void calcLookAtPos(sead::Vector3f* pos) override;
    void loadParams() override;
};
KSYS_CHECK_SIZE_NX150(NeckRotateToPlayer, 0x38);

}  // namespace uking::behavior
