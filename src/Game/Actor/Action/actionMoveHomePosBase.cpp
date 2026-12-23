#include "Game/Actor/Action/actionMoveHomePosBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

MoveHomePosBase::MoveHomePosBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MoveHomePosBase::~MoveHomePosBase() = default;

bool MoveHomePosBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MoveHomePosBase::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mIsReturn_s) {
        mEndOffset.e = sead::Vector3f::zero.e;
        mStartOffset.setAdd(mEndOffset, sead::Vector3f::ey * *mDynMoveDis_d);
    } else {
        mStartOffset.e = sead::Vector3f::zero.e;
        mEndOffset.setAdd(mStartOffset, sead::Vector3f::ey * *mDynMoveDis_d);
    }
}

void MoveHomePosBase::leave_() {
    if (auto* body = getMainBody()) {
        body->setLinearVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());
        body->setAngularVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());
    }
}

void MoveHomePosBase::loadParams_() {
    getStaticParam(&mIsReturn_s, "IsReturn");
    getDynamicParam(&mDynMoveDis_d, "DynMoveDis");
    getDynamicParam(&mDynMoveSpeed_d, "DynMoveSpeed");
}

void MoveHomePosBase::calc_() {
    ksys::act::ai::Action::calc_();
}

ksys::phys::RigidBody* MoveHomePosBase::getMainBody() const {
    return mActor->getMainBody();
}

}  // namespace uking::action
