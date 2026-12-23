#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetAttension : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetAttension, ksys::act::ai::Behavior)
public:
    explicit SetAttension(const InitArg& arg);
    ~SetAttension() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mSetState_s{};
    sead::SafeString mAttKey_s{};
};
KSYS_CHECK_SIZE_NX150(SetAttension, 0x40);

}  // namespace uking::behavior
