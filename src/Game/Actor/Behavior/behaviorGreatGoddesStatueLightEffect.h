#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GreatGoddesStatueLightEffect : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GreatGoddesStatueLightEffect, ksys::act::ai::Behavior)
public:
    explicit GreatGoddesStatueLightEffect(const InitArg& arg);
    ~GreatGoddesStatueLightEffect() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    sead::SafeString mFlagName_s{};
};
KSYS_CHECK_SIZE_NX150(GreatGoddesStatueLightEffect, 0x38);

}  // namespace uking::behavior
