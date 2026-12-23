#include "Game/Actor/Action/actionStopBase.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

StopBase::StopBase(const InitArg& arg) : ActionEx(arg) {}

void StopBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void StopBase::leave_() {
    ActionEx::leave_();
}

void StopBase::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
}

void StopBase::calc_() {
    auto* actor = mActor;
    const sead::Vector3f gravity = act::getActorGravity(actor) * (1.0f / (30.0f * 30.0f));
    act::dampHorizontalLinearVelocity(actor, gravity, *mPosReduceRatio_s);
    act::reduceAngularVelocityByRatio(actor, *mAngReduceRatio_s);
}

}  // namespace uking::action
