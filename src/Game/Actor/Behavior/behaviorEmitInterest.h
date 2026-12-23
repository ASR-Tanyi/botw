#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class EmitInterest : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(EmitInterest, ksys::act::ai::Behavior)
public:
    explicit EmitInterest(const InitArg& arg);
    ~EmitInterest() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mLevel_s{};
    const bool* mIsTargetNPC_s{};
};
KSYS_CHECK_SIZE_NX150(EmitInterest, 0x38);

}  // namespace uking::behavior
