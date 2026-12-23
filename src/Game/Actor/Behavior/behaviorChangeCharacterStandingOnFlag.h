#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ChangeCharacterStandingOnFlag : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ChangeCharacterStandingOnFlag, ksys::act::ai::Behavior)
public:
    explicit ChangeCharacterStandingOnFlag(const InitArg& arg);
    ~ChangeCharacterStandingOnFlag() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mChangeScaleLimit_s{};
    const bool* mSetValue_s{};
};
KSYS_CHECK_SIZE_NX150(ChangeCharacterStandingOnFlag, 0x38);

}  // namespace uking::behavior
