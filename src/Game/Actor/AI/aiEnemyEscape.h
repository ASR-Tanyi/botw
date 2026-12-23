#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class EnemyEscape : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyEscape, ksys::act::ai::Ai)
public:
    explicit EnemyEscape(const InitArg& arg);
    ~EnemyEscape() override;

    bool isChangeable() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    sead::Vector3f* mTargetPos_d = nullptr;
    const int* mTumbleTime_s = nullptr;
    const int* mTumbleRand_s = nullptr;
    const int* mEscapeTime_s = nullptr;
    const int* mEscapeRand_s = nullptr;
    const float* mEscapeDist_s = nullptr;
    ksys::Timer mTumbleTimer{0, 0};
    bool _74 = false;
    ksys::Timer mEscapeTimer;
};

}  // namespace uking::ai
