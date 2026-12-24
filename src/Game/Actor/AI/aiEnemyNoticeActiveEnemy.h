#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyNoticeActiveEnemy : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyNoticeActiveEnemy, ksys::act::ai::Ai)
public:
    explicit EnemyNoticeActiveEnemy(const InitArg& arg);
    ~EnemyNoticeActiveEnemy() override;

    bool isFinished() const override {
        return mFlags.isOn(Flag::Finished) ||
               (isCurrentChild("行動") && getCurrentChild()->isFinished());
    }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    virtual void updateLookAt();
    void changeToNoticeChild();
    void changeToActChild();

    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x40
    ksys::act::BaseProcLink* mTargetActor_d{};
    f32 _48 = 0.0f;
    s32 _4c = 0;
    s32 _50 = 0;
    f32 _54 = 0.0f;
    s32 _58;
    s32 _5c;
};

}  // namespace uking::ai
