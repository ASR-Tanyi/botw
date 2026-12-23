#include "Game/Actor/Action/actionMoveToTargetDir.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

MoveToTargetDir::MoveToTargetDir(const InitArg& arg) : MoveToTargetBase(arg) {}

MoveToTargetDir::~MoveToTargetDir() = default;

bool MoveToTargetDir::init_(sead::Heap* heap) {
    return MoveToTargetBase::init_(heap);
}

void MoveToTargetDir::enter_(ksys::act::ai::InlineParamPack* params) {
    MoveToTargetBase::enter_(params);
    if (auto* body = mActor->getMainBody())
        body->changeMotionType(ksys::phys::MotionType::Keyframed);
    mTargetPos = *mDynTargetPos_d;
}

bool MoveToTargetDir::advancePosTowardTarget(sead::Vector3f* pos,
                                             const sead::Vector3f& target_pos) {
    MoveToTargetBase::advancePosTowardTarget(pos, target_pos);
    return false;
}

void MoveToTargetDir::leave_() {
    MoveToTargetBase::leave_();
    if (auto* body = mActor->getMainBody())
        body->changeMotionType(ksys::phys::MotionType::Dynamic);
}

void MoveToTargetDir::loadParams_() {
    MoveToTargetBase::loadParams_();
    getDynamicParam(&mFrontDir_d, "FrontDir");
    getDynamicParam(&mDynTargetPos_d, "DynTargetPos");
    getDynamicParam(&mDynStartPos_d, "DynStartPos");
    getMapUnitParam(&mRailMoveSpeed_m, "RailMoveSpeed");
}

void MoveToTargetDir::calc_() {
    MoveToTargetBase::calc_();
}

}  // namespace uking::action
