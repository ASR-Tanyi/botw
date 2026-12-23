#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayerMoveNoise : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayerMoveNoise, ksys::act::ai::Behavior)
public:
    explicit PlayerMoveNoise(const InitArg& arg);

    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mNoiseValue_s{};
    const f32* mMaxSpeed_s{};
    const f32* mMaxNoise_s{};
    const bool* mIsVec3_s{};
};
KSYS_CHECK_SIZE_NX150(PlayerMoveNoise, 0x48);

}  // namespace uking::behavior
