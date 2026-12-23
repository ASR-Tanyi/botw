#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ActorFlagSetterAttensionNotice : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ActorFlagSetterAttensionNotice, ksys::act::ai::Behavior)
public:
    explicit ActorFlagSetterAttensionNotice(const InitArg& arg);
    ~ActorFlagSetterAttensionNotice() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mMode_s{};
    const bool* mSetValue_s{};
};
KSYS_CHECK_SIZE_NX150(ActorFlagSetterAttensionNotice, 0x38);

}  // namespace uking::behavior
