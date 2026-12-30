#include "KingSystem/ActorSystem/Awareness/actAITerror.h"
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/Shape/physSphereShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace ksys::act {

bool AITerror::init(sead::Heap* heap) {
    phys::SphereParam param;
    param.name = "ExtendEmitterSensor";
    param.motion_type = phys::MotionType::Keyframed;
    param.contact_layer = phys::ContactLayer::SensorTerror;
    param.radius = 1.0f;

    if (mUserTag.mActor && mUserTag.mActor->getPhysics())
        mBody = mUserTag.mActor->getPhysics()->createSphereRigidBody(&param, heap);

    if (!mBody)
        return false;

    mBody->setUserTag(&mUserTag);
    return true;
}

bool AITerror::removeFromWorld() {
    if (!mBody)
        return true;
    return mBody->removeFromWorldAndResetLinks();
}

void AITerror::finalize() {
    if (mHolder)
        mHolder->removeTerror(this);

    if (mBody) {
        mBody->removeFromWorldImmediatelyAndResetLinks();
        if (mUserTag.mActor && mUserTag.mActor->getPhysics()) {
            mUserTag.mActor->getPhysics()->deleteRigidBody(mBody);
            mBody = nullptr;
        }
    }
}

void AITerror::setLevel(const s32& type, f32 level, u32 layer_mask) {
    mUserTag.mTypeMask.setBit(type);
    mUserTag.mSource.addLevel(type, level, layer_mask);
}

void AITerror::setRadius(f32 radius) {
    if (radius > 0.0f && mBody) {
        mBody->setRadius(radius);
        mUserTag.mSource.setRadius(radius);
    }
}

f32 AITerror::getRadius() const {
    if (!mBody)
        return -1.0f;
    return mBody->getRadius();
}

bool AITerror::registerTo(AwarenessSourceHolderBase* holder, AITerror* previous) {
    if (!mBody)
        return false;
    if (mHolder)
        return false;

    if (!mBody->isAddedToWorld()) {
        auto* actor = mUserTag.mActor;
        sead::Matrix34f mtx = actor->getMtx();
        if (_b0.isOn(1)) {
            sead::Vector3f pos;
            if (actor->x_18(&pos)) {
                sead::Vector3f offset;
                offset.setRotated(mtx, mLocalOffset);
                pos += offset;
                pos += mOffset;
                mtx.setTranslation(pos);
            }
        }
        mBody->setTransform(mtx);
        mBody->addToWorld();
    }

    if (previous) {
        previous->mLinks.next = this;
        mLinks.prev = previous;
    }

    mHolder = holder;
    return true;
}

bool AITerror::isRegistered() const {
    return mHolder != nullptr;
}

void AITerror::unregister() {
    if (!mBody)
        return;

    if (mHolder) {
        mLinks.erase();
        mHolder = nullptr;
    }

    if (mBody->isAddedToWorld())
        mBody->removeFromWorld();
}

void AITerror::update() {
    auto* awareness = Awareness::instance();
    if (!awareness)
        return;

    if (awareness->checkFlag(Awareness::Flag::Paused) ||
        awareness->checkFlag(Awareness::Flag::EventActive)) {
        return;
    }

    if (!mBody || !mBody->isAddedToWorld())
        return;

    auto* actor = mUserTag.mActor;
    sead::Matrix34f mtx = actor->getMtx();
    sead::Vector3f offset;
    offset.setRotated(mtx, mLocalOffset);
    sead::Vector3f pos;
    mtx.getTranslation(pos);
    if (_b0.isOn(1))
        actor->x_18(&pos);
    pos += offset;
    pos += mOffset;
    mtx.setTranslation(pos);
    mBody->changePositionAndRotation(mtx);

    AwarenessSourceBase* source = &mUserTag.mSource;
    if (source->getScaledLevel(1) > 0.0f)
        awareness->addLink(mBody);
    if (source->getScaledLevel(2) > 0.0f)
        awareness->addLink2(mBody, 4);
}

}  // namespace ksys::act
