#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class DownSwingAttack : public ActionEx {
    SEAD_RTTI_OVERRIDE(DownSwingAttack, ActionEx)
public:
    explicit DownSwingAttack(const InitArg& arg);

    bool isChangeable() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void* _20{};
    s32 _28{};
    s32 _2c{};
    s32 _30{};
    s32 _34{};
    s32 _38{};
    s32 _3c{};
    s32 _40{};
    s32 _44{};
    s32 _48{};
    s32 _4c{};
    s32 _50{};
    s32 _54{};
    void* _58{};
    void* _60{};
    s32 _68{};
    s32 _6c{};
    s32 _70{};
    s32 _74{};
    s32 _78{};
    s32 _7c{};
    act::IgnoreSmallHitDamageCallback _80;
    sead::Matrix33f _a8;
    ksys::VFRValue _cc{0.0f};
    ksys::VFRValue _d8{0.0f};
    ksys::Timer mTimer{0, 0};
    bool _f0{};
    bool _f1{};
    bool _f2{};
    s32 _f4{};
    s32 _f8{};
    s32 _fc{};
    s32 _100 = -1;
};

}  // namespace uking::action
