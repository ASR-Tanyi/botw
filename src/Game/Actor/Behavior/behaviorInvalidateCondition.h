#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class InvalidateCondition : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(InvalidateCondition, ksys::act::ai::Behavior)
public:
    explicit InvalidateCondition(const InitArg& arg);
    ~InvalidateCondition() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const bool* mInvalidBurn_s{};
    const bool* mInvalidIce_s{};
    const bool* mInvalidElectric_s{};
};
KSYS_CHECK_SIZE_NX150(InvalidateCondition, 0x40);

}  // namespace uking::behavior
