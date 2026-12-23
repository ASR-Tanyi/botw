#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class FadeLeaf : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(FadeLeaf, ksys::act::ai::Behavior)
public:
    explicit FadeLeaf(const InitArg& arg);
    ~FadeLeaf() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void updateModelAlphaByCameraCollision();
    void leave() override;
    void loadParams() override;

protected:
    const f32* mAlphaLower_s{};
    const f32* mAlphaSpeed_s{};
    s32 _38;
    s32 _3c;
    s32 _40;
    s32 _44;
    s32 _48;
    s32 _4c;
    f32 mAlpha = 1.0f;
};
KSYS_CHECK_SIZE_NX150(FadeLeaf, 0x58);

}  // namespace uking::behavior
