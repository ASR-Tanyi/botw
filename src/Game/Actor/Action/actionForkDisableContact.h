#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class ForkDisableContact : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkDisableContact, ksys::act::ai::Action)
public:
    explicit ForkDisableContact(const InitArg& arg);
    ~ForkDisableContact() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void disableActorContactLayers();

    sead::SafeString _20{};
    sead::SafeString _30{};
    sead::SafeString _40{};
    sead::SafeString _50{};
    sead::SafeString _60{};
    // static_param at offset 0x70
    const int* mRecoverDelayTimeMin_s{};
    void* _78{};
    bool _80 = true;
    void* _88{};
    bool _90 = true;
    void* _98{};
    bool _a0 = true;
    void* _a8{};
    bool _b0 = true;
    void* _b8{};
    bool _c0 = true;
    ksys::Timer mTimer;
};

}  // namespace uking::action
