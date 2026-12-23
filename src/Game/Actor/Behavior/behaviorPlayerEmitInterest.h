#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayerEmitInterest : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayerEmitInterest, ksys::act::ai::Behavior)
public:
    explicit PlayerEmitInterest(const InitArg& arg);
    ~PlayerEmitInterest() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mLevelBase_s{};
    const s32* mLevelNaked_s{};
    const bool* mIsTargetNPC_s{};
};
KSYS_CHECK_SIZE_NX150(PlayerEmitInterest, 0x40);

}  // namespace uking::behavior
