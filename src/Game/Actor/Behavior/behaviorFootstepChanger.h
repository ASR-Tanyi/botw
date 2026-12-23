#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class FootstepChanger : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(FootstepChanger, ksys::act::ai::Behavior)
public:
    explicit FootstepChanger(const InitArg& arg);
    ~FootstepChanger() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mChangeDuration_s{};
    sead::SafeString mFootstepKey_s{};
};
KSYS_CHECK_SIZE_NX150(FootstepChanger, 0x40);

}  // namespace uking::behavior
