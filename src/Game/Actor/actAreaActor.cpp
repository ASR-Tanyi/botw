#include "Game/Actor/actAreaActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/physMaterialMask.h"

namespace uking::act {

void AreaActor::preDelete2_(const PreDeleteArg& arg) {
    mApplyMaterialMaskFn = nullptr;

    if (mBody) {
        if (mBody->isAddedToWorld())
            mBody->removeFromWorldImmediatelyAndResetLinks();
        if (mBody) {
            delete mBody;
            mBody = nullptr;
        }
    }

    if (mCollisionInfo) {
        ksys::phys::CollisionInfo::free(mCollisionInfo);
        mCollisionInfo = nullptr;
    }

    if (mContactPointInfo) {
        ksys::phys::ContactPointInfo::free(mContactPointInfo);
        mContactPointInfo = nullptr;
    }
}

bool AreaActor::shouldInit_() {
    ksys::act::BaseProc::shouldInit_();
    mJobHandlers[int(ksys::act::JobType::Calc2)] = nullptr;
    mShape = getShape();
    mShapeScale = mScale;
    return true;
}

void AreaActor::requestSetUpMaybe() {
    mSetUpStateMaybe = 0;
}

void AreaActor::applyMaterialMask(const ksys::phys::MaterialMask& mask) {
    if (mApplyMaterialMaskFn == ApplyMaterialMaskFn(nullptr))
        return;
    (this->*mApplyMaterialMaskFn)(mask);
}

void AreaActor::setCharacterStandingOnEnabled(bool enabled) {
    if (auto* body = getColBody())
        body->setNoCharStandingOn(!enabled);
}

bool AreaActor::isCharacterStandingOnEnabled() {
    auto* body = getColBody();
    return body && !body->hasFlag(ksys::phys::RigidBody::Flag::NoCharStandingOn);
}

void AreaActor::setUpColBody(ksys::phys::RigidBody* body) {
    body->setCollisionInfo(mCollisionInfo);
    body->setContactPointInfo(mContactPointInfo);
    body->updateCollidableQualityType(true);
}

void AreaActor::setUpMaterialMask() {
    applyMaterialMask(ksys::phys::MaterialMask(0u));
}

ksys::phys::ContactLayer AreaActor::getContactLayer() {
    return ksys::phys::ContactLayer::size();
}

void* AreaActor::m153() {
    return nullptr;
}

void AreaActor::setUpContactLayers() {}

}  // namespace uking::act
