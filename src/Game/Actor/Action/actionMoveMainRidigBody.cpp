#include "Game/Actor/Action/actionMoveMainRidigBody.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

MoveMainRidigBody::MoveMainRidigBody(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MoveMainRidigBody::~MoveMainRidigBody() {
    mRefPosVibrateChecker.release();
}

bool MoveMainRidigBody::init_(sead::Heap* heap) {
    return mRefPosVibrateChecker.acquire(heap, mRefPosVibrateChecker_a);
}

void MoveMainRidigBody::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    if (auto* body = mActor->getMainBody()) {
        _60 = !body->hasFlag(ksys::phys::RigidBody::Flag::_2000000);
        body->clearFlag2000000(false);
    } else {
        setFailed();
    }

    if (*mVibrateMemoryStep_s > 0 && *mVibrateCheckFrame_s > 0) {
        if (auto* checker = mRefPosVibrateChecker.get()) {
            checker->setMemoryStep(*mVibrateMemoryStep_s);
            checker->setCheckFrame(*mVibrateCheckFrame_s);
            checker->reset();
        }
    }
}

void MoveMainRidigBody::leave_() {
    if (auto* body = mActor->getMainBody())
        body->clearFlag2000000(_60);
}

void MoveMainRidigBody::loadParams_() {
    getStaticParam(&mFinLength_s, "FinLength");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mVibrateStopCheck_s, "VibrateStopCheck");
    getStaticParam(&mVibrateCheckFrame_s, "VibrateCheckFrame");
    getStaticParam(&mVibrateMemoryStep_s, "VibrateMemoryStep");
    getStaticParam(&mTargetPosOffset_s, "TargetPosOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mRefPosVibrateChecker_a, "RefPosVibrateChecker");
}

void MoveMainRidigBody::calc_() {
    ksys::act::ai::Action::calc_();
}

bool MoveMainRidigBody::isFinished() const {
    if (Action::isFinished())
        return true;
    const sead::Vector3f target_pos = *mTargetPos_d + *mTargetPosOffset_s;
    return (mActor->getMtx().getTranslation() - target_pos).length() < *mFinLength_s;
}

}  // namespace uking::action
