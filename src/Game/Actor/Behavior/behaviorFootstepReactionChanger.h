#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class FootstepReactionChanger : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(FootstepReactionChanger, ksys::act::ai::Behavior)
public:
    explicit FootstepReactionChanger(const InitArg& arg);
    ~FootstepReactionChanger() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mChangeDuration_s{};
    sead::SafeString mReactionType_s{};
    sead::SafeString mScaleType_s{};
    s32 mReactionType = 0;
    s32 mScaleType = 2;
};
KSYS_CHECK_SIZE_NX150(FootstepReactionChanger, 0x58);

}  // namespace uking::behavior
