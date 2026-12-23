#pragma once

#include "KingSystem/ActorSystem/Awareness/actAITerror.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SpeedTerror : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SpeedTerror, ksys::act::ai::Behavior)
public:
    explicit SpeedTerror(const InitArg& arg);
    ~SpeedTerror() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    /// @return the mask of the layers that react to the terror.
    u32 getLayerMask() const {
        u32 mask = 0;
        if (*mIsPlayerLayer_s)
            mask |= 0x1;
        if (*mIsNpcLayer_s)
            mask |= 0x2;
        if (*mIsEnemyLayer_s)
            mask |= 0x4;
        if (*mIsGuardianLayer_s)
            mask |= 0x8;
        if (*mIsImpulseLayer_s)
            mask |= 0x10;
        if (*mIsFireLayer_s)
            mask |= 0x20;
        if (*mIsInsectLayer_s)
            mask |= 0x40;
        if (*mIsHorseLayer_s)
            mask |= 0x80;
        if (*mIsAnimalLayer_s)
            mask |= 0x100;
        if (*mIsWolfLinkLayer_s)
            mask |= 0x200;
        if (*mIsIceLayer_s)
            mask |= 0x400;
        if (*mIsElectricLayer_s)
            mask |= 0x800;
        return mask;
    }

    ksys::act::AITerror mTerror{mActor};
    const s32* mLevel_s{};
    const f32* mRadius_s{};
    const f32* mSpeedTh_s{};
    const f32* mRemoveSpTh_s{};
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
};
KSYS_CHECK_SIZE_NX150(SpeedTerror, 0x160);

}  // namespace uking::behavior
