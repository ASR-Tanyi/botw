#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyWaitViewItem : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyWaitViewItem, ksys::act::ai::Ai)
public:
    explicit EnemyWaitViewItem(const InitArg& arg);
    ~EnemyWaitViewItem() override;

    bool isFailed() const override {
        return mFlags.isOn(Flag::Failed) || getCurrentChild()->isFailed();
    }
    bool isFinished() const override { return mFlags.isOn(Flag::Finished); }
    bool isChangeable() const override { return getCurrentChild()->isChangeable(); }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void changeToGathering();
    void changeToDejected();
    void changeToGaze();
    void changeToJeer();

    virtual void m34() {}
    virtual void m35() {}
    virtual void m36() {}

    // dynamic_param at offset 0x38
    ksys::act::BaseProcLink* mTargetActor_d{};
};

}  // namespace uking::ai
