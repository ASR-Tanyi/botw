#include "Game/Actor/Behavior/behaviorTerrorBehavior.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"

namespace uking::behavior {

bool TerrorBehavior::hasUpdateForPreDeleteCb() {
    return true;
}

bool TerrorBehavior::updateForPreDelete() {
    return !mTerror.getBody() || !mTerror.getBody()->isAddedToWorld();
}

u32 TerrorBehavior::getLayerMask() const {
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

TerrorBehavior::TerrorBehavior(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

bool TerrorBehavior::init_(sead::Heap* heap) {
    mTerror.init(heap);
    return true;
}

TerrorBehavior::~TerrorBehavior() {
    mTerror.finalize();
}

void TerrorBehavior::enter() {
    auto* holder = mActor->getAwarenessSourceHolder();
    if (!holder)
        return;

    mTerror.setRadius(*mRadius_s);
    const f32 level = *mLevel_s;
    const u32 layer_mask = getLayerMask();
    mTerror.setLevel(2, level, layer_mask);
    holder->addTerror(&mTerror);
}

void TerrorBehavior::calc() {
    const f32 ratio = *mOffsetSpeedRatio_s;
    if (ratio > 0.0f)
        mTerror.setOffset(ratio * mActor->getVelocity());
}

void TerrorBehavior::leave() {
    if (auto* holder = mActor->getAwarenessSourceHolder())
        holder->removeTerror(&mTerror);
}

void TerrorBehavior::loadParams() {
    getStaticParam(&mLevel_s, "Level");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mOffsetSpeedRatio_s, "OffsetSpeedRatio");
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
