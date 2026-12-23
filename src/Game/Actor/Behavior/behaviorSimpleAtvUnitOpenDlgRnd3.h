#pragma once

#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpenDlgBase.h"

namespace uking::behavior {

class SimpleAtvUnitOpenDlgRnd3 : public SimpleAtvUnitOpenDlgBase {
    SEAD_RTTI_OVERRIDE(SimpleAtvUnitOpenDlgRnd3, SimpleAtvUnitOpenDlgBase)
public:
    explicit SimpleAtvUnitOpenDlgRnd3(const InitArg& arg);
    ~SimpleAtvUnitOpenDlgRnd3() override;

    const sead::SafeString& getLabelName() override {
        if (mMessageIdx == 2)
            return mLabelName3_s;
        if (mMessageIdx == 1)
            return mLabelName2_s;
        return mLabelName_s;
    }
    s32 getMessageCount() override { return 3; }
    u32 getMessageMask() override { return 7; }
    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    sead::SafeString mLabelName2_s{};
    sead::SafeString mLabelName3_s{};
};
KSYS_CHECK_SIZE_NX150(SimpleAtvUnitOpenDlgRnd3, 0xb0);

}  // namespace uking::behavior
