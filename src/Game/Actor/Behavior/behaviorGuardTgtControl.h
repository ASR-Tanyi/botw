#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GuardTgtControl : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GuardTgtControl, ksys::act::ai::Behavior)
public:
    explicit GuardTgtControl(const InitArg& arg);
    ~GuardTgtControl() override;

    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    sead::SafeString mGuardTgtName_s{};
    bool _38{};
};
KSYS_CHECK_SIZE_NX150(GuardTgtControl, 0x40);

}  // namespace uking::behavior
