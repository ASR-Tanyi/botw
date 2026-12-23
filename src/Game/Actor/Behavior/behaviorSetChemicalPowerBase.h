#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetChemicalPowerBase : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetChemicalPowerBase, ksys::act::ai::Behavior)
public:
    explicit SetChemicalPowerBase(const InitArg& arg);
    ~SetChemicalPowerBase() override;

    virtual void setChemicalPowerEnabled(bool enabled);
    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const bool* mIsSetOn_s{};
    const bool* mIsOnOffensive_s{};
};

}  // namespace uking::behavior
