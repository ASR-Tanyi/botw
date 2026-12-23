#pragma once

#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpenSimpleDialog.h"

namespace uking::behavior {

class BeastGanonWPPrincessShout : public SimpleAtvUnitOpenSimpleDialog {
    SEAD_RTTI_OVERRIDE(BeastGanonWPPrincessShout, SimpleAtvUnitOpenSimpleDialog)
public:
    explicit BeastGanonWPPrincessShout(const InitArg& arg);
    ~BeastGanonWPPrincessShout() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void startDialogTimer() override;
    const sead::SafeString& getLabelName() override {
        switch (mMessageIdx) {
        case 1:
            return mLabelName2_s;
        case 2:
            return mLabelName3_s;
        case 3:
            return mLabelName4_s;
        case 4:
            return mLabelName5_s;
        case 5:
            return mLabelName6_s;
        case 6:
            return mLabelName7_s;
        case 7:
            return mLabelName8_s;
        case 8:
            return mLabelName9_s;
        case 9:
            return mLabelName10_s;
        default:
            return mLabelName_s;
        }
    }

protected:
    s32 mMessageIdx = 0;
    u16 mShownMessages = 0;
    const s32* mSingleIdx_s{};
    sead::SafeString mLabelName2_s{};
    sead::SafeString mLabelName3_s{};
    sead::SafeString mLabelName4_s{};
    sead::SafeString mLabelName5_s{};
    sead::SafeString mLabelName6_s{};
    sead::SafeString mLabelName7_s{};
    sead::SafeString mLabelName8_s{};
    sead::SafeString mLabelName9_s{};
    sead::SafeString mLabelName10_s{};
    void* mWeakPointActiveFlag_a{};
};
KSYS_CHECK_SIZE_NX150(BeastGanonWPPrincessShout, 0x130);

}  // namespace uking::behavior
