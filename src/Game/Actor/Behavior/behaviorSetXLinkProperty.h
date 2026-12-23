#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetXLinkProperty : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetXLinkProperty, ksys::act::ai::Behavior)
public:
    explicit SetXLinkProperty(const InitArg& arg);
    ~SetXLinkProperty() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mPropertyIndex_s{};
    const f32* mValue_s{};
    const f32* mResetValue_s{};
};
KSYS_CHECK_SIZE_NX150(SetXLinkProperty, 0x40);

}  // namespace uking::behavior
