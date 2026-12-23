#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class NeckControlBase : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(NeckControlBase, ksys::act::ai::Behavior)
public:
    explicit NeckControlBase(const InitArg& arg);
    ~NeckControlBase() override;

    virtual bool shouldStopLookAt() { return false; }
    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    virtual void calcLookAtPos(sead::Vector3f* pos) {}

protected:
    const f32* mOffsetToTargetDirXZ_s{};
    const bool* mIsUpdatePos_s{};
};

}  // namespace uking::behavior
