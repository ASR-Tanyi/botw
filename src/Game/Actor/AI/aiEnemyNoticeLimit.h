#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyNoticeLimit : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyNoticeLimit, ksys::act::ai::Ai)
public:
    explicit EnemyNoticeLimit(const InitArg& arg);

    bool isFailed() const override {
        return mFlags.isOn(Flag::Failed) || getCurrentChild()->isFailed();
    }
    bool isFinished() const override {
        return mFlags.isOn(Flag::Finished) || getCurrentChild()->isFinished();
    }
    bool isChangeable() const override {
        return ksys::act::ai::Ai::isChangeable() || getCurrentChild()->isChangeable();
    }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;

protected:
    void changeToWithinLimitChild();
    void changeToOverLimitChild();

    // static_param at offset 0x38
    const int* mOverNum_s{};
};

}  // namespace uking::ai
