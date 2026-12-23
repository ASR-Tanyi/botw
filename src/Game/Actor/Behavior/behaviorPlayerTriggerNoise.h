#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayerTriggerNoise : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayerTriggerNoise, ksys::act::ai::Behavior)
public:
    explicit PlayerTriggerNoise(const InitArg& arg);

    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mNoiseValue_s{};
    bool _30 = true;
};
KSYS_CHECK_SIZE_NX150(PlayerTriggerNoise, 0x38);

}  // namespace uking::behavior
