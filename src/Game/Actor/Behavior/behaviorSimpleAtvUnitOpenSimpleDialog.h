#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SimpleAtvUnitOpenSimpleDialog : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SimpleAtvUnitOpenSimpleDialog, ksys::act::ai::Behavior)
public:
    explicit SimpleAtvUnitOpenSimpleDialog(const InitArg& arg);
    ~SimpleAtvUnitOpenSimpleDialog() override;

    bool updateForPreDelete() override;
    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void openDialog();
    void leave() override;
    void loadParams() override;
    virtual const sead::SafeString& getLabelName() { return mLabelName_s; }
    virtual bool shouldSuppressDialog() { return false; }
    virtual void startDialogTimer();

protected:
    const s32* mCloseOption_s{};
    const s32* mTimer_s{};
    const s32* mDelayTimer_s{};
    const s32* mType_s{};
    const bool* mOnce_s{};
    sead::SafeString mMstxtName_s{};
    sead::SafeString mLabelName_s{};
    void* mSimpleDialogUnit_a{};
    void* _78 = nullptr;
    f32 mTimer = 0.0f;
    bool _84 = false;
    bool _85 = false;
};
KSYS_CHECK_SIZE_NX150(SimpleAtvUnitOpenSimpleDialog, 0x88);

}  // namespace uking::behavior
