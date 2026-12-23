#pragma once

#include "Game/Actor/actMessage3DText.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class ShowMessage3D : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(ShowMessage3D, ksys::act::ai::Behavior)
public:
    explicit ShowMessage3D(const InitArg& arg);
    ~ShowMessage3D() override;

    void enter() override;
    void calc() override;
    void loadParams() override;
    virtual void buildMessageLabel(sead::BufferedSafeString* label);

protected:
    const s32* mDelayFrame_s{};
    const bool* mIsCloseOtherMessage_s{};
    const bool* mUseVoiceFolder_s{};
    sead::SafeString mLabelName_s{};
    uking::act::Message3DText mText;
};
KSYS_CHECK_SIZE_NX150(ShowMessage3D, 0x128);

}  // namespace uking::behavior
