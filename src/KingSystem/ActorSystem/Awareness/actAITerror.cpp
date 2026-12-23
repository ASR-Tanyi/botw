#include "KingSystem/ActorSystem/Awareness/actAITerror.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySphere.h"

namespace ksys::act {

bool AITerror::removeFromWorld() {
    if (!mBody)
        return true;
    return mBody->removeFromWorldAndResetLinks();
}

void AITerror::setLevel(const s32& type, f32 level, u32 layer_mask) {
    mUserTag.mTypeMask.setBit(type);
    mUserTag.mSource.addLevel(type, level, layer_mask);
}

void AITerror::setRadius(f32 radius) {
    if (radius > 0.0f && mBody) {
        mBody->setRadius(radius);
        mUserTag.mSource._4c = radius;
    }
}

f32 AITerror::getRadius() const {
    if (!mBody)
        return -1.0f;
    return mBody->getRadius();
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

}  // namespace ksys::act
