#pragma once

#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpDlgRestWpTimeR3Base.h"

namespace uking::behavior {

class SimpleAtvUnitOpDlgRestWpTimeR3 : public SimpleAtvUnitOpDlgRestWpTimeR3Base {
    SEAD_RTTI_OVERRIDE(SimpleAtvUnitOpDlgRestWpTimeR3, SimpleAtvUnitOpDlgRestWpTimeR3Base)
public:
    explicit SimpleAtvUnitOpDlgRestWpTimeR3(const InitArg& arg);
    ~SimpleAtvUnitOpDlgRestWpTimeR3() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void selectMessageVariant() override;
    void loadParams() override;
    const sead::SafeString& getLabelName() override {
        if (mMessageIdx == 2)
            return mLabelName3_s;
        if (mMessageIdx == 1)
            return mLabelName2_s;
        return mLabelName_s;
    }

protected:
    sead::SafeString mLabelName3_s{};
    sead::SafeString mLabelName2_s{};
    u8 mShownMessages = 0;
    s32 mMessageIdx = 0;
};
KSYS_CHECK_SIZE_NX150(SimpleAtvUnitOpDlgRestWpTimeR3, 0xc0);

}  // namespace uking::behavior
