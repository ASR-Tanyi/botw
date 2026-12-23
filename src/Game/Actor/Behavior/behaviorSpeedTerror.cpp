#include "Game/Actor/Behavior/behaviorSpeedTerror.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

SpeedTerror::SpeedTerror(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SpeedTerror::~SpeedTerror() {
    mTerror.finalize();
}

bool SpeedTerror::init_(sead::Heap* heap) {
    mTerror.init(heap);
    return true;
}

void SpeedTerror::enter() {
    auto& terror = mTerror;
    const f32 level = *mLevel_s;
    const u32 layer_mask = getLayerMask();
    terror.setLevel(2, level, layer_mask);
    mTerror.setRadius(*mRadius_s);
}

// FIXME: implement
void SpeedTerror::calc() {}

void SpeedTerror::leave() {
    if (auto* holder = mActor->getAwarenessSourceHolder())
        holder->removeTerror(&mTerror);
}

void SpeedTerror::loadParams() {
    getStaticParam(&mLevel_s, "Level");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mSpeedTh_s, "SpeedTh");
    getStaticParam(&mRemoveSpTh_s, "RemoveSpTh");
    getStaticParam(&mIsPlayerLayer_s, "IsPlayerLayer");
    getStaticParam(&mIsNpcLayer_s, "IsNpcLayer");
    getStaticParam(&mIsEnemyLayer_s, "IsEnemyLayer");
    getStaticParam(&mIsGuardianLayer_s, "IsGuardianLayer");
    getStaticParam(&mIsImpulseLayer_s, "IsImpulseLayer");
    getStaticParam(&mIsFireLayer_s, "IsFireLayer");
    getStaticParam(&mIsInsectLayer_s, "IsInsectLayer");
    getStaticParam(&mIsHorseLayer_s, "IsHorseLayer");
    getStaticParam(&mIsAnimalLayer_s, "IsAnimalLayer");
    getStaticParam(&mIsWolfLinkLayer_s, "IsWolfLinkLayer");
    getStaticParam(&mIsIceLayer_s, "IsIceLayer");
    getStaticParam(&mIsElectricLayer_s, "IsElectricLayer");
}

}  // namespace uking::behavior
