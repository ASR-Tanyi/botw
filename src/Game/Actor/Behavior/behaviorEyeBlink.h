#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class EyeBlink : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(EyeBlink, ksys::act::ai::Behavior)
public:
    explicit EyeBlink(const InitArg& arg);
    ~EyeBlink() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mTimerMin_s{};
    const s32* mTimerMax_s{};
    const s32* mBlinkCount_s{};
    sead::SafeString mLeftEyeLidName_s{};
    sead::SafeString mRightEyeLidName_s{};
    const sead::Vector3f* mCloseOffset_s{};
    f32 mBlinkTimer = 0.0f;
};
KSYS_CHECK_SIZE_NX150(EyeBlink, 0x70);

}  // namespace uking::behavior
