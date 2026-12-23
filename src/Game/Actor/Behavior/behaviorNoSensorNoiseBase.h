#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class NoSensorNoiseBase : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(NoSensorNoiseBase, ksys::act::ai::Behavior)
public:
    explicit NoSensorNoiseBase(const InitArg& arg);

    virtual f32 getNoiseLevel() const { return *mNoiseValue_s; }
    void loadParams() override;
    void calc() override;
    void leave() override;
    void stopNoise();
    void startNoise();
    void enter() override { mIsNoiseEnabled = false; }

protected:
    const f32* mNoiseValue_s{};
    const bool* mIsShock_s{};
    bool mIsNoiseEnabled = false;
};

}  // namespace uking::behavior
