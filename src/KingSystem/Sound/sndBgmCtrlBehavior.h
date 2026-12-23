#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace ksys::snd {

class BgmCtrlBehavior : public act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(BgmCtrlBehavior, act::ai::Behavior)
public:
    explicit BgmCtrlBehavior(const InitArg& arg);
    ~BgmCtrlBehavior() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mFadeTime_s{};
    sead::SafeString mCtrlType_s{};
    sead::SafeString mBgmName_s{};
};
KSYS_CHECK_SIZE_NX150(BgmCtrlBehavior, 0x50);

}  // namespace ksys::snd
