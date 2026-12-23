#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AwarenessScale : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AwarenessScale, ksys::act::ai::Behavior)
public:
    explicit AwarenessScale(const InitArg& arg);
    ~AwarenessScale() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mSight_s;
    const f32* mHearing_s;
    const f32* mTerror_s;
    const f32* mWorry_s;
};
KSYS_CHECK_SIZE_NX150(AwarenessScale, 0x48);

}  // namespace uking::behavior
