#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetStaticSystemGroupHandler : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetStaticSystemGroupHandler, ksys::act::ai::Behavior)
public:
    explicit SetStaticSystemGroupHandler(const InitArg& arg);
    ~SetStaticSystemGroupHandler() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mType_s{};
    const bool* mOnLeaveReset_s{};
};
KSYS_CHECK_SIZE_NX150(SetStaticSystemGroupHandler, 0x38);

}  // namespace uking::behavior
