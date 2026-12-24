#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SimpleLiftable : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SimpleLiftable, ksys::act::ai::Ai)
public:
    explicit SimpleLiftable(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;

protected:
protected:
    virtual void resetLiftState();
    virtual void changeToInitialChild();
    virtual bool isNormalState();
    void changeToNormalChild();
    virtual void onGrabbed() {}
};

}  // namespace uking::ai
