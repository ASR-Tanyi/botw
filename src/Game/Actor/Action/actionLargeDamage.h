#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class LargeDamage : public ActionEx {
    SEAD_RTTI_OVERRIDE(LargeDamage, ActionEx)
public:
    explicit LargeDamage(const InitArg& arg);
    ~LargeDamage() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mActionTime_s{};
    ksys::Timer mTimer;
    ksys::VFRValue _34;
    sead::Vector3f mImpactDir;
    s32 mState = 0;
    bool _50 = false;
};

}  // namespace uking::action
