#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class OnTrgGuardOffTargetXLinkCreateBase : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(OnTrgGuardOffTargetXLinkCreateBase, ksys::act::ai::Behavior)
public:
    explicit OnTrgGuardOffTargetXLinkCreateBase(const InitArg& arg);
    ~OnTrgGuardOffTargetXLinkCreateBase() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    virtual void setXLinkMtx(sead::Matrix34f* mtx) {}

protected:
    sead::SafeString mKey_s{};
};

}  // namespace uking::behavior
