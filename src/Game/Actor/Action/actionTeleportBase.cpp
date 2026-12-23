#include "Game/Actor/Action/actionTeleportBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::action {

TeleportBase::TeleportBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

TeleportBase::~TeleportBase() = default;

bool TeleportBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void TeleportBase::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    mState = 0;
    act::disableActorPhysicsAndTargeting(actor, &mPhysicsState, *mIsLifeGageKeep_s, false);
    if (auto* x = actor->get598())
        x->_26.set(1);
    if (!mEffectName_s.isEmpty())
        ksys::xlink::xlinkSearchAndEmit(actor, mEffectName_s.cstr(), ksys::xlink::LinkType::Both,
                                        nullptr);
    if (!actor->getCharacterController() && !actor->getMainBody()) {
        mState = 4;
        setFailed();
    }
}

void TeleportBase::onTeleportEnd() {
    if (auto* controller = mActor->getCharacterController())
        controller->setMoveSpeed(0);
    else if (auto* body = mActor->getMainBody())
        body->setLinearVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());

    const sead::Vector3f dir = getLookAtPos() - mActor->getMtx().getTranslation();
    faceDir(dir);
}

void TeleportBase::leave_() {
    act::restoreActorPhysicsAndTargeting(mActor, &mPhysicsState, *mIsLifeGageKeep_s);
    if (auto* x = mActor->get598())
        x->_26.reset(1);
}

const sead::Vector3f& TeleportBase::getTargetPosParam() const {
    return *mTargetPos_d;
}

const sead::Vector3f& TeleportBase::getTeleportPos() const {
    return *mTargetPos_d;
}

void TeleportBase::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mIsUseChangePos_s, "IsUseChangePos");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mEffectName_s, "EffectName");
    getStaticParam(&mIsLifeGageKeep_s, "IsLifeGageKeep");
}

void TeleportBase::calc_() {
    ksys::act::ai::Action::calc_();
}

bool TeleportBase::findValidPos(const sead::Vector3f& pos, sead::Vector3f* out) {
    out->e = pos.e;
    return true;
}

}  // namespace uking::action
