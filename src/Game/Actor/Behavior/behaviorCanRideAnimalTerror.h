#pragma once

#include "Game/Actor/Behavior/behaviorTerrorBehavior.h"
#include "KingSystem/System/Timer.h"

namespace uking::behavior {

class CanRideAnimalTerror : public TerrorBehavior {
    SEAD_RTTI_OVERRIDE(CanRideAnimalTerror, TerrorBehavior)
public:
    explicit CanRideAnimalTerror(const InitArg& arg);
    ~CanRideAnimalTerror() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void updateTerrorLevelByTimer();
    void leave() override;
    void loadParams() override;

protected:
    const s32* mLevelForRiddenPlayer_s{};
    ksys::Timer mRiddenTimer;
    bool mIsRidden = false;
};
KSYS_CHECK_SIZE_NX150(CanRideAnimalTerror, 0x170);

}  // namespace uking::behavior
