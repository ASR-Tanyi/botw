#pragma once

#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class BombExplode : public ActionEx {
    SEAD_RTTI_OVERRIDE(BombExplode, ActionEx)
public:
    explicit BombExplode(const InitArg& arg);
    ~BombExplode() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    ksys::Timer mTimer{0, 0};
    void* _28{};
    void* _30{};
    void* _38{};
    void* _40{};
    void* _48{};
    f32 _50{};
    s32 _54{};
    f32 _58{};
};

}  // namespace uking::action
