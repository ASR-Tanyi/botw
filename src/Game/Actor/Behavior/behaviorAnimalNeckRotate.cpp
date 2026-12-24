#include "Game/Actor/Behavior/behaviorAnimalNeckRotate.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actBoneControlUtil.h"
#include "KingSystem/ActorSystem/actBoneControlSpine.h"

namespace uking::behavior {

AnimalNeckRotate::AnimalNeckRotate(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

AnimalNeckRotate::~AnimalNeckRotate() = default;

bool AnimalNeckRotate::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void AnimalNeckRotate::enter() {}

// FIXME: implement
void AnimalNeckRotate::calc() {}

void AnimalNeckRotate::leave() {
    auto* spine = uking::act::getBoneControlSpine(mActor);
    if (!spine)
        return;

    uking::ai::clearBoneControlLookAt(mActor);
    spine->setOffsetAngleLR(0.0, false);
    spine->resetRotRate();
    spine->resetRetRotRate();
}

void AnimalNeckRotate::loadParams() {
    getStaticParam(&mLimitAngleLR_s, "LimitAngleLR");
    getStaticParam(&mRotRate_s, "RotRate");
    getStaticParam(&mResetRotRate_s, "ResetRotRate");
    getStaticParam(&mIsUseParentRotOffset_s, "IsUseParentRotOffset");
}

}  // namespace uking::behavior
