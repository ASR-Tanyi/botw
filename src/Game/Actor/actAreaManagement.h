#pragma once

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

/// An actor that manages areas (such as ActorObserverTag).
class AreaManagement : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(AreaManagement, ksys::act::Actor)
public:
    static ksys::act::BaseProc* construct(const CreateArg& arg, sead::Heap* heap);

    explicit AreaManagement(const CreateArg& arg);
    ~AreaManagement() override = default;

    void onEnterCalcInit() override;
    void preCalc() override {}
    void postCalc() override {}
    void postSensorCalc() override;
    int getCalcTiming() override { return 2; }

    bool is843() const { return _843; }

protected:
    void onJobPush2_(ksys::act::JobType type) override;

    void updateAreas();

    /* 0x83c */ s32 mNumAreas = 0;
    /* 0x840 */ u8 mTimer = 0;
    /* 0x841 */ bool mIsAnythingInAreas = false;
    /* 0x842 */ bool mIsWatchingNpc = false;
    /* 0x843 */ bool _843 = false;
};
KSYS_CHECK_SIZE_NX150(AreaManagement, 0x848);

/// @return whether the actor is an ActorObserverTag that observes a NPC.
bool isActorObserverTagWatchingNpc(ksys::act::Actor* actor);

}  // namespace uking::act
