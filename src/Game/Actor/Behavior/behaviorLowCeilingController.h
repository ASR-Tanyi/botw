#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class LowCeilingController : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(LowCeilingController, ksys::act::ai::Behavior)
public:
    explicit LowCeilingController(const InitArg& arg);
    ~LowCeilingController() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mChangeFrame_s{};
    const f32* mReverseFrame_s{};
    sead::SafeString mShapeName_s{};
    s32 _48 = 0;
    s32 mShapeIdx = -1;
    f32 _50 = 0.0f;
};
KSYS_CHECK_SIZE_NX150(LowCeilingController, 0x58);

}  // namespace uking::behavior
