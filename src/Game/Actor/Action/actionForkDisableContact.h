#pragma once

#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace ksys::phys {
class RigidBody;
}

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
    struct Body {
        ksys::phys::RigidBody* body = nullptr;
        bool is_disabled = true;
    };
    void calc_() override;
    virtual bool shouldEnableContacts() = 0;
    virtual bool shouldKeepContactsEnabled() = 0;
    void disableActorContactLayers();
    void disableContacts();
    void enableContacts();

    sead::SafeArray<sead::SafeString, 5> mBodyNames_s;
    // static_param at offset 0x70
    const int* mRecoverDelayTimeMin_s{};
    sead::SafeArray<Body, 5> mBodies;
    ksys::Timer mTimer;
};

}  // namespace uking::action
