#include "Game/Actor/Action/actionTargetCircle.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

TargetCircle::TargetCircle(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool TargetCircle::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void TargetCircle::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    sead::Vector3f vec;
    act::getActorGravity(&vec, actor);
    const auto& velocity = actor->getVelocity();
    sead::Vector3f up_dir = -vec;
    if (up_dir.normalize() < sead::Mathf::epsilon())
        up_dir.set(sead::Vector3f::ey);

    sead::Vector3f up;
    up.set(up_dir);
    ksys::util::projectOnPlane(&vec, velocity, up);
    mSpeed.value = mSpeed.prev_value = vec.length();
    mRotSpeed = actor->getAngVelocity().length();
    act::initActorRotationMatrix(&mRotMtx, actor);

    mRotDir = *mRotDir_d;
    if (mRotDir == 0)
        mRotDir = (sead::GlobalRandom::instance()->getU32() & 2) - 1;

    actor->getASList()->x_6(-mRotDir * 90.0f, 9, 0);
    mFlags.set(Flag::Changeable);
}

void TargetCircle::leave_() {
    ksys::act::ai::Action::leave_();
}

void TargetCircle::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mRotDist_s, "RotDist");
    getDynamicParam(&mRotDir_d, "RotDir");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void TargetCircle::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
