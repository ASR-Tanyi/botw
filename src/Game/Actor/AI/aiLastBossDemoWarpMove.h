#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LastBossDemoWarpMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LastBossDemoWarpMove, ksys::act::ai::Ai)
public:
    explicit LastBossDemoWarpMove(const InitArg& arg);
    ~LastBossDemoWarpMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
protected:
    virtual void changeToWarpDisappear();
    virtual void changeToWarpMove();
};

}  // namespace uking::ai
