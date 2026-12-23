#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SimpleAtvUnitOpDlgRestWpTimeR3Base : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SimpleAtvUnitOpDlgRestWpTimeR3Base, ksys::act::ai::Behavior)
public:
    explicit SimpleAtvUnitOpDlgRestWpTimeR3Base(const InitArg& arg);
    ~SimpleAtvUnitOpDlgRestWpTimeR3Base() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    virtual const sead::SafeString& getLabelName() { return mLabelName_s; }
    virtual void selectMessageVariant() {}

protected:
    const s32* mCloseOption_s{};
    const s32* mTimer_s{};
    const s32* mType_s{};
    const s32* mRestTime_s{};
    sead::SafeString mMstxtName_s{};
    sead::SafeString mLabelName_s{};
    bool* mIsWeakPointAppearMode_a{};
    bool* mInBeastGanonVoiceSequence_a{};
    void* mWeakPointCounter_a{};
    void* mSimpleDialogUnit_a{};
    void* _88 = nullptr;
    bool _90 = false;
};

}  // namespace uking::behavior
