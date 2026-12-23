#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionFork.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class OnEnterSwapActorBase : public Fork {
    SEAD_RTTI_OVERRIDE(OnEnterSwapActorBase, Fork)
public:
    explicit OnEnterSwapActorBase(const InitArg& arg);
    ~OnEnterSwapActorBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual bool getSwapActorName(sead::BufferedSafeString* name) { return false; }

    // static_param at offset 0x30
    const bool* mOnGroundPos_s{};
    ksys::act::BaseProcLink mSwapActorLink;
    sead::Matrix34f mSwapActorMtx;
};

}  // namespace uking::action
