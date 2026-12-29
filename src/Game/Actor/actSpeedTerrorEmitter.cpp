#include "Game/Actor/actSpeedTerrorEmitter.h"
#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include "Game/Actor/actMagneComponent.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/Awareness/actAITerror.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/System/VFR.h"

namespace uking::act {

static const ksys::res::GParamListObjectGlobal* getGlobalParam() {
    auto* global = ksys::act::GlobalParameter::instance();
    return global ? global->getGlobalParam() : nullptr;
}

static f32 getModelRadius(ksys::act::Actor* actor) {
    if (auto* model = actor->getModel()) {
        if (auto* unit = model->getUnits().unsafeAt(0)->mModelUnit)
            return actor->getScale().x * unit->getBoundingSphere(0).getRadius();
    }
    return 1.0f;
}

KSYS_ALWAYS_INLINE inline void SpeedTerrorEmitter::updateLevelAndRadius() {
    if (!mTerror)
        return;

    const auto* param = getGlobalParam();
    const f32 radius = getModelRadius(mActor);
    f32 offset = 0;
    if (param) {
        if (radius >= param->mSpeedTerrorLevelCheckRadius.ref())
            setSpeedTerrorLevelHuge();
        else
            setSpeedTerrorLevel();
        offset = param->mTerrorRadiusOffset.ref();
    }
    mTerror->setRadius(radius + offset);
}

static bool isHeldWeapon(ksys::act::Actor* actor) {
    auto* weapon = sead::DynamicCast<Weapon>(actor);
    return weapon && weapon->hasParentActor();
}

SpeedTerrorEmitter::SpeedTerrorEmitter() = default;

SpeedTerrorEmitter::~SpeedTerrorEmitter() {
    SpeedTerrorEmitter::finalize();
}

void SpeedTerrorEmitter::finalize() {
    if (mActor)
        mActor = nullptr;

    if (mTerror) {
        mTerror->finalize();
        delete mTerror;
        mTerror = nullptr;
    }
}

bool SpeedTerrorEmitter::removeSensorBody() {
    return mTerror && mTerror->removeFromWorld();
}

bool SpeedTerrorEmitter::init(sead::Heap* heap, ksys::act::Actor* actor) {
    if (!actor)
        return false;

    mTerror = new (heap) ksys::act::AITerror(actor);
    if (!mTerror || !mTerror->init(heap))
        return false;

    mActor = actor;
    updateTerrorLevelAndRadius();
    return true;
}

void SpeedTerrorEmitter::updateTerrorLevelAndRadius() {
    if (!mTerror)
        return;

    mSlowTimer = 0;
    updateLevelAndRadius();
    mTerror->setB0(1);
}

void SpeedTerrorEmitter::setSpeedTerrorLevelHuge() {
    if (!mTerror)
        return;
    if (auto* param = getGlobalParam()) {
        const f32 level = param->mSpeedTerrorLevelHuge.ref();
        mTerror->setLevel(2, level, 0x10);
    }
}

void SpeedTerrorEmitter::setSpeedTerrorLevel() {
    if (!mTerror)
        return;
    if (auto* param = getGlobalParam()) {
        const f32 level = param->mSpeedTerrorLevel.ref();
        mTerror->setLevel(2, level, 0x10);
    }
}

// NON_MATCHING: the results of the two chase branches are tested in different ways (tbz <-> cbz)
void SpeedTerrorEmitter::updateRegistration(bool force) {
    auto* holder = mActor->getAwarenessSourceHolder();
    if (!holder)
        return;

    if ((mActor->getMagneComponent() && mActor->getMagneComponent()->isMagneGrabbed()) ||
        mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_40000000) ||
        mActor->getModelBindInfo() || isHeldWeapon(mActor)) {
        unregister();
        mSlowTimer = 0;
        return;
    }

    bool is_fast = false;
    f32 time = 0;
    if (auto* body = mActor->getMainBody()) {
        sead::Vector3f velocity;
        body->getLinearVelocity(&velocity);
        const f32 speed = velocity.length();
        f32 min_speed = 0;
        if (auto* param = getGlobalParam()) {
            time = param->mTerrorRegistTimer.ref();
            min_speed = param->mTerrorRegistSpeed.ref();
        }
        if (mFlags.isOn(1))
            updateSpeedTerrorLevelAndRadius(false);
        is_fast = speed >= min_speed;
    }

    if (is_fast || force) {
        if (mTerror && !mTerror->isRegistered())
            holder->addTerror(mTerror);
        mSlowTimer = 0;
    } else if (sead::Mathf::chase(&mSlowTimer, time, ksys::VFR::instance()->getDeltaFrame())) {
        unregister();
    }
}

void SpeedTerrorEmitter::updateSpeedTerrorLevelAndRadius(bool) {
    updateLevelAndRadius();
}

void SpeedTerrorEmitter::unregister() {
    auto* holder = mActor->getAwarenessSourceHolder();
    if (holder && mTerror)
        holder->removeTerror(mTerror);
}

void SpeedTerrorEmitter::updateRadius(bool use_offset) {
    if (!mTerror)
        return;

    const auto* param = getGlobalParam();
    const f32 radius = getModelRadius(mActor);
    f32 offset = 0;
    if (param && use_offset)
        offset = param->mTerrorRadiusOffset.ref();
    mTerror->setRadius(radius + offset);
}

void SpeedTerrorEmitter::setPos(const sead::Vector3f& pos) {
    if (mTerror)
        mTerror->setOffset(pos);
}

f32 SpeedTerrorEmitter::getSensorRadius() const {
    if (!mTerror)
        return 0.00001f;
    return mTerror->getRadius();
}

}  // namespace uking::act
