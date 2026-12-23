#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetIsAffectWeak : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetIsAffectWeak, ksys::act::ai::Behavior)
public:
    explicit SetIsAffectWeak(const InitArg& arg);
    ~SetIsAffectWeak() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const bool* mIsAffect_s{};
    bool _30 = true;
};
KSYS_CHECK_SIZE_NX150(SetIsAffectWeak, 0x38);

}  // namespace uking::behavior
