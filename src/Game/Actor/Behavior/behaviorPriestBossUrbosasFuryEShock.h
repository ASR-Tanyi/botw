#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PriestBossUrbosasFuryEShock : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PriestBossUrbosasFuryEShock, ksys::act::ai::Behavior)
public:
    explicit PriestBossUrbosasFuryEShock(const InitArg& arg);
    ~PriestBossUrbosasFuryEShock() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const bool* mElectricShock_s{};
    bool* mPriestBossUrbosasFuryEShock_a{};
};
KSYS_CHECK_SIZE_NX150(PriestBossUrbosasFuryEShock, 0x38);

}  // namespace uking::behavior
