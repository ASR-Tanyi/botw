#include "Game/Actor/Action/actionAnmTimingBackWalk.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

AnmTimingBackWalk::AnmTimingBackWalk(const InitArg& arg) : BackWalkWithAS(arg) {}

AnmTimingBackWalk::~AnmTimingBackWalk() = default;

bool AnmTimingBackWalk::init_(sead::Heap* heap) {
    return BackWalkWithAS::init_(heap);
}

void AnmTimingBackWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    BackWalkWithAS::enter_(params);
}

void AnmTimingBackWalk::leave_() {
    BackWalkWithAS::leave_();
}

void AnmTimingBackWalk::loadParams_() {
    BackWalkWithAS::loadParams_();
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
}

void AnmTimingBackWalk::calc_() {
    if (ai::checkASHoldEventActive(mActor, 0x2f, nullptr, 0, 0)) {
        BackWalkWithAS::calc_();
        return;
    }

    finishIfASDone();

    auto* actor = mActor;
    const sead::Vector3f gravity = act::getActorGravity(actor) * (1.0f / (30.0f * 30.0f));
    act::dampHorizontalLinearVelocity(actor, gravity, *mPosReduceRatio_s);
    act::reduceAngularVelocityByRatio(actor, *mAngReduceRatio_s);
}

}  // namespace uking::action
