#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class GanonBeastFirstMessage : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GanonBeastFirstMessage, ksys::act::ai::Behavior)
public:
    explicit GanonBeastFirstMessage(const InitArg& arg);
    ~GanonBeastFirstMessage() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void showNextMessage();
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mCloseOption_s{};
    const s32* mDelayTimer_s{};
    const s32* mType_s{};
    const s32* mInterval_s{};
    const bool* mOnce_s{};
    sead::SafeString mMstxtName_s{};
    sead::SafeString mLabelName_s{};
    sead::SafeString mLabelName2_s{};
    sead::SafeString mLabelName3_s{};
    s32* mGanonBeastVoiceSequenceCount_a{};
    void* mSimpleDialogUnit_a{};
    void* _a0 = nullptr;
    f32 mTimer = 0.0f;
    s32 mMessageIdx = 0;
    s32 mState = 0;
    bool _b4 = false;
};
KSYS_CHECK_SIZE_NX150(GanonBeastFirstMessage, 0xb8);

}  // namespace uking::behavior
