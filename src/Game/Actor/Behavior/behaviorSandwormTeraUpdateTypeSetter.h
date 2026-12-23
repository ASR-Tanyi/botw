#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SandwormTeraUpdateTypeSetter : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SandwormTeraUpdateTypeSetter, ksys::act::ai::Behavior)
public:
    explicit SandwormTeraUpdateTypeSetter(const InitArg& arg);
    ~SandwormTeraUpdateTypeSetter() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mUpdateType_s{};
};
KSYS_CHECK_SIZE_NX150(SandwormTeraUpdateTypeSetter, 0x30);

}  // namespace uking::behavior
