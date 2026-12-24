#pragma once

#include "Game/Actor/actTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyNoticeSound : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyNoticeSound, ksys::act::ai::Ai)
public:
    explicit EnemyNoticeSound(const InitArg& arg);

    bool isFinished() const override {
        return mFlags.isOn(Flag::Finished) ||
               (isCurrentChild("行動") && getCurrentChild()->isFinished());
    }
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    virtual void changeToNotice();
    virtual void updateLookAt();

    void changeToNoticeChildMaybe();
    void changeToActionChild();

    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    act::SimpleTimer mTimer;
};

}  // namespace uking::ai
