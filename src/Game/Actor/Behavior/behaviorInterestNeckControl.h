#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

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
    s32 _30 = 0;
    s32 _34 = 0;
    f32 _38 = -1.0f;
    s32 _3c = 0;
    s32 _40 = 0;
    s32 _44 = 0;
    f32 _48 = 0.0f;
    f32 _4c = 0.0f;
    f32 _50 = 0.0f;
    s32 _54 = 0;
};
KSYS_CHECK_SIZE_NX150(InterestNeckControl, 0x58);

}  // namespace uking::behavior
