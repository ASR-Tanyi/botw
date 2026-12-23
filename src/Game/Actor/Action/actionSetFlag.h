#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SetFlag : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SetFlag, ksys::act::ai::Action)
public:
    explicit SetFlag(const InitArg& arg);
    ~SetFlag() override;

    bool oneShot_() override;
    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

protected:
    virtual const sead::SafeString& getFlagName() const = 0;
    virtual void makeFlagName() = 0;
};

}  // namespace uking::action
