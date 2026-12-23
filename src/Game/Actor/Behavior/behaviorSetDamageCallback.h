#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::behavior {

class SetDamageCallback : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetDamageCallback, ksys::act::ai::Behavior)
public:
    explicit SetDamageCallback(const InitArg& arg);
    ~SetDamageCallback() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

    virtual ksys::act::DamageCallback* getDamageCallback() = 0;

protected:
    const s32* mTiming_s{};
};

}  // namespace uking::behavior
