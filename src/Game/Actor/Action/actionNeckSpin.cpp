#include "Game/Actor/Action/actionNeckSpin.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

NeckSpin::NeckSpin(const InitArg& arg) : StopASPlay(arg) {}

bool NeckSpin::init_(sead::Heap* heap) {
    return StopASPlay::init_(heap);
}

void NeckSpin::enter_(ksys::act::ai::InlineParamPack* params) {
    StopASPlay::enter_(params);
    auto* actor = mActor;
    sead::Vector3f pos;
    ai::getActorBonePos(&pos, actor);
    _58.value = _58.prev_value = *mSpinSpeed_s / 30.0f;
    _64 = ai::getBoneControlTotalAngleLR(actor);
    updateNeckSpin();
    mFlags.set(Flag::Changeable);
}

void NeckSpin::leave_() {
    ai::clearBoneControlLookAnglesMaybe(mActor);
    StopASPlay::leave_();
}

void NeckSpin::updateNeckSpin() {
    _64 += getSpinSpeed();
    _64 = ksys::util::normalizeAngle(_64);
    ai::setBoneControlLookAnglesMaybe(mActor, _64, *mNeckUDAngle_s);
}

void NeckSpin::loadParams_() {
    StopASPlay::loadParams_();
    getStaticParam(&mSpinSpeed_s, "SpinSpeed");
    getStaticParam(&mNeckUDAngle_s, "NeckUDAngle");
}

void NeckSpin::calc_() {
    _58.updateStats();
    updateNeckSpin();
    StopASPlay::calc_();
}

}  // namespace uking::action
