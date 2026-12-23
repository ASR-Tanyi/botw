#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class EnemyHideShootingBattle : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyHideShootingBattle, ksys::act::ai::Ai)
public:
    explicit EnemyHideShootingBattle(const InitArg& arg);
    ~EnemyHideShootingBattle() override;

    bool isFailed() const override {
        return mFlags.isOn(Flag::Failed) || getCurrentChild()->isFailed();
    }
    bool isChangeable() const override { return getCurrentChild()->isChangeable(); }
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    bool _40 = false;
    ksys::Timer mTimer{0, 0};
};

}  // namespace uking::ai
