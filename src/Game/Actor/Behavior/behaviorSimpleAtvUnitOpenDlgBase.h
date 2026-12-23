#pragma once

#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpenSimpleDialog.h"

namespace uking::behavior {

class SimpleAtvUnitOpenDlgBase : public SimpleAtvUnitOpenSimpleDialog {
    SEAD_RTTI_OVERRIDE(SimpleAtvUnitOpenDlgBase, SimpleAtvUnitOpenSimpleDialog)
public:
    explicit SimpleAtvUnitOpenDlgBase(const InitArg& arg);
    ~SimpleAtvUnitOpenDlgBase() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void startDialogTimer() override;
    virtual s32 getMessageCount() { return 1; }
    virtual u32 getMessageMask() { return 1; }

protected:
    u16 mShownMessages = 0;
    s32 mMessageIdx = 0;
};

}  // namespace uking::behavior
