#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SpeedEmitInterest : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SpeedEmitInterest, ksys::act::ai::Behavior)
public:
    explicit SpeedEmitInterest(const InitArg& arg);
    ~SpeedEmitInterest() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mLevel_s{};
    const f32* mSpeed_s{};
    const bool* mIsTargetNPC_s{};
};
KSYS_CHECK_SIZE_NX150(SpeedEmitInterest, 0x40);

}  // namespace uking::behavior
