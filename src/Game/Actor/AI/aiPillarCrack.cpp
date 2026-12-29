#include "Game/Actor/AI/aiPillarCrack.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::ai {

PillarCrack::PillarCrack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PillarCrack::~PillarCrack() = default;

bool PillarCrack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PillarCrack::enter_(ksys::act::ai::InlineParamPack* params) {
    mDamageCallback.mActor = mActor;
    mDamageCallback._30 = 3;
    mDamageCallback._34 = 12;
    addDamageCallback(mActor, 4, &mDamageCallback);
    changeChild("通常");
}

void PillarCrack::calc_() {}

void PillarCrack::leave_() {
    removeDamageCallback(mActor, &mDamageCallback);
}

void PillarCrack::loadParams_() {}

}  // namespace uking::ai
