#pragma once

#include <xlink2/xlink2Handle.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class PlayerSlipXLinkEventBehavior : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayerSlipXLinkEventBehavior, ksys::act::ai::Behavior)
public:
    explicit PlayerSlipXLinkEventBehavior(const InitArg& arg);
    ~PlayerSlipXLinkEventBehavior() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    xlink2::Handle _28;
    xlink2::Handle _38;
    f32 _48 = 0.0f;
    s32 _4c = 0;
    bool _50 = false;
    bool _51 = false;
};
KSYS_CHECK_SIZE_NX150(PlayerSlipXLinkEventBehavior, 0x58);

}  // namespace uking::behavior
