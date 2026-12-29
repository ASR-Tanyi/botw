#include "Game/Actor/actBeam.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actHitInfo.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::act {

ksys::act::BaseProc* Beam::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) Beam(arg);
}

bool Beam::prepareInit_(sead::Heap* heap, PrepareArg& arg) {
    return BeamBase::prepareInit_(heap, arg);
}

void Beam::onEnterCalcInit() {
    BeamBase::onEnterCalcInit();
    mBody = mMainBody;
    mAtkBody = const_cast<ksys::phys::RigidBody*>(findPhysicsBody("Atk", "AtkBody"));
}

void Beam::postCalc() {
    BeamBase::postCalc();
}

void Beam::updateMtxFromPhysics() {
    if (hasAttackInfo(this)) {
        auto* info = getAttackInfo(this, 0);
        const bool has_hit = (info->flags & 0xb) != 0;
        mBody->setPosition(info->pos, ksys::phys::PropagateToLinkedMotions{true});
        mAtkBody->setPosition(info->pos, ksys::phys::PropagateToLinkedMotions{true});
        if (has_hit) {
            setMtxDirect(mBody->getTransform());
            updateTailEffect(info->pos, mTailPos);
            setTailPos(info->pos);
        }
    } else {
        auto* contact_info = mBody->getContactPointInfo();
        if (contact_info && contact_info->getNumContactPoints() != 0 &&
            contact_info->begin().isValid()) {
            const auto pos = contact_info->begin().getPointPosition(
                ksys::phys::ContactPointInfo::Iterator::Point::BodyB);
            auto mtx = mBody->getTransform();
            mtx.setTranslation(pos);
            mBody->changePositionAndRotation(mtx, sead::Mathf::epsilon());
            mAtkBody->changePositionAndRotation(mtx, sead::Mathf::epsilon());
        }
    }
    BeamBase::updateMtxFromPhysics();
}

void Beam::getFrontPos(sead::Vector3f* pos) {
    mBody->getPosition(pos);
}

}  // namespace uking::act
