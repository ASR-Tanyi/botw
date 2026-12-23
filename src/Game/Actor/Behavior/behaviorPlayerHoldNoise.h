#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayerHoldNoise : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayerHoldNoise, ksys::act::ai::Behavior)
public:
    explicit PlayerHoldNoise(const InitArg& arg);

    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mNoiseValue_s{};
};
KSYS_CHECK_SIZE_NX150(PlayerHoldNoise, 0x30);

}  // namespace uking::behavior
