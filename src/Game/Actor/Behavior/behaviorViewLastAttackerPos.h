#pragma once

#include "Game/Actor/Behavior/behaviorNeckControlBase.h"

namespace uking::behavior {

class ViewLastAttackerPos : public NeckControlBase {
    SEAD_RTTI_OVERRIDE(ViewLastAttackerPos, NeckControlBase)
public:
    explicit ViewLastAttackerPos(const InitArg& arg);
    ~ViewLastAttackerPos() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void calcLookAtPos(sead::Vector3f* pos) override;
};
KSYS_CHECK_SIZE_NX150(ViewLastAttackerPos, 0x38);

}  // namespace uking::behavior
