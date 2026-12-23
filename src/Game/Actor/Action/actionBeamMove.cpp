#include "Game/Actor/Action/actionBeamMove.h"
#include "Game/Actor/actHitInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::action {

BeamMove::BeamMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BeamMove::~BeamMove() = default;

bool BeamMove::init_(sead::Heap* heap) {
    mMainBody = mActor->getMainBody();
    mAtkBody = const_cast<ksys::phys::RigidBody*>(mActor->findPhysicsBody("Atk", "AtkBody"));
    mAtkExplodeBody =
        const_cast<ksys::phys::RigidBody*>(mActor->findPhysicsBody("Atk", "AtkExplode"));
    if (!mMainBody || !mAtkBody)
        return false;
    mMainBody->enableContactLayer(ksys::phys::ContactLayer::EntityNPC);
    mMainBody->enableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
    return true;
}

void BeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void BeamMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void BeamMove::loadParams_() {
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mShieldDamage_s, "ShieldDamage");
    getStaticParam(&mForceExplodeFrame_s, "ForceExplodeFrame");
    getAITreeVariable(&mIsReflectThrownBullet_a, "IsReflectThrownBullet");
}

void BeamMove::calc_() {
    ksys::act::ai::Action::calc_();
}

bool BeamMove::shouldReflect(act::AttackInfo* info) {
    return (info->flags & 0xa) != 0;
}

bool BeamMove::shouldDeflect(act::AttackInfo* info) {
    return (info->flags & 1) != 0;
}

void BeamMove::getReflectDir(sead::Vector3f* dir) {
    *dir = -mMoveDir;
}

void BeamMove::stopAtHitPos(act::AttackInfo* info) {
    if (!info)
        return;
    sead::Matrix34f mtx;
    mMainBody->getTransform(&mtx);
    mtx.setTranslation(info->pos);
    mMainBody->setTransform(mtx);
    mAtkBody->setTransform(mtx);
    mMainBody->setLinearVelocity(sead::Vector3f::zero);
    mAtkBody->setLinearVelocity(sead::Vector3f::zero);
    if (mAtkExplodeBody) {
        mAtkExplodeBody->setTransform(mtx);
        mAtkExplodeBody->setLinearVelocity(sead::Vector3f::zero);
    }
    setFinished();
}

f32 BeamMove::getReflectSpeedScale() {
    return 0.3f;
}

bool BeamMove::checkRayCastHitAndStop() {
    sead::Vector3f hit_pos;
    if (_6a || !rayCastMoveSegment(&hit_pos))
        return false;

    _6a = true;
    sead::Matrix34f mtx;
    mMainBody->getTransform(&mtx);
    mtx.setTranslation(hit_pos);
    mMainBody->changePositionAndRotation(mtx, sead::Mathf::epsilon());
    mAtkBody->changePositionAndRotation(mtx, sead::Mathf::epsilon());
    if (mAtkExplodeBody)
        mAtkExplodeBody->changePositionAndRotation(mtx, sead::Mathf::epsilon());
    return true;
}

void BeamMove::initMoveDirAndSpeed() {
    mMoveDir = mActor->getVelocity();
    mMoveSpeed = mMoveDir.normalize() * 30.0f;
}

s32 BeamMove::getAttackPower() {
    return mActor->getParam()->getRes().mGParamList->getAttack()->mPower.ref();
}

s32 BeamMove::getAttackPowerForPlayer() {
    return mActor->getParam()->getRes().mGParamList->getAttack()->mPowerForPlayer.ref();
}

s32 BeamMove::getAttackAttr() {
    return 2;
}

void BeamMove::setBeamLinearVelocity() {
    const sead::Vector3f velocity = mMoveDir * mMoveSpeed;
    mMainBody->setLinearVelocity(velocity);
    mAtkBody->setLinearVelocity(velocity);
}

}  // namespace uking::action
