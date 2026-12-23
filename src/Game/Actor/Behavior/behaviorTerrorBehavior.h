#pragma once

#include "KingSystem/ActorSystem/Awareness/actAITerror.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class TerrorBehavior : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(TerrorBehavior, ksys::act::ai::Behavior)
public:
    explicit TerrorBehavior(const InitArg& arg);
    ~TerrorBehavior() override;

    bool hasUpdateForPreDeleteCb() override;
    bool updateForPreDelete() override;
    u32 getLayerMask() const;
    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const s32* mLevel_s{};
    const f32* mRadius_s{};
    const f32* mOffsetSpeedRatio_s{};
    const bool* mIsPlayerLayer_s{};
    const bool* mIsNpcLayer_s{};
    const bool* mIsEnemyLayer_s{};
    const bool* mIsGuardianLayer_s{};
    const bool* mIsImpulseLayer_s{};
    const bool* mIsFireLayer_s{};
    const bool* mIsInsectLayer_s{};
    const bool* mIsHorseLayer_s{};
    const bool* mIsAnimalLayer_s{};
    const bool* mIsWolfLinkLayer_s{};
    const bool* mIsIceLayer_s{};
    const bool* mIsElectricLayer_s{};
    ksys::act::AITerror mTerror{mActor};
};
KSYS_CHECK_SIZE_NX150(TerrorBehavior, 0x158);

}  // namespace uking::behavior
