#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class CutGrass : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(CutGrass, ksys::act::ai::Behavior)
public:
    explicit CutGrass(const InitArg& arg);
    ~CutGrass() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mCutRange_s{};
    const f32* mIntensity_s{};
    const bool* mIsCallEffect_s{};
};
KSYS_CHECK_SIZE_NX150(CutGrass, 0x40);

}  // namespace uking::behavior
