#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/System/Timer.h"

namespace uking::behavior {

class InterestNeckControl : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(InterestNeckControl, ksys::act::ai::Behavior)
public:
    explicit InterestNeckControl(const InitArg& arg);
    ~InterestNeckControl() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const bool* mIgnorePlayerByTimePass_s{};
    f32 mIgnorePlayerTime = 0.0f;
    f32 mCancelIgnorePlayerTime = 0.0f;
    f32 _38 = -1.0f;
    s32 _3c = 0;
    ksys::Timer mIgnorePlayerTimer;
    ksys::Timer mCancelIgnorePlayerTimer;
};
KSYS_CHECK_SIZE_NX150(InterestNeckControl, 0x58);

}  // namespace uking::behavior
