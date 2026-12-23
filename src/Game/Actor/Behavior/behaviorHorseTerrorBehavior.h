#pragma once

#include "Game/Actor/Behavior/behaviorTerrorBehavior.h"

namespace uking::behavior {

class HorseTerrorBehavior : public TerrorBehavior {
    SEAD_RTTI_OVERRIDE(HorseTerrorBehavior, TerrorBehavior)
public:
    explicit HorseTerrorBehavior(const InitArg& arg);
    ~HorseTerrorBehavior() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mGear1Level_s{};
    const s32* mGear2Level_s{};
    const s32* mGear3Level_s{};
    const s32* mGearTopLevel_s{};
    const f32* mOffsetDistanceSec_s{};
};
KSYS_CHECK_SIZE_NX150(HorseTerrorBehavior, 0x180);

}  // namespace uking::behavior
