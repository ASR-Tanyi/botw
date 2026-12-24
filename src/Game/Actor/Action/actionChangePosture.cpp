#include "Game/Actor/Action/actionChangePosture.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ChangePosture::ChangePosture(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ChangePosture::~ChangePosture() = default;

bool ChangePosture::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ChangePosture::oneShot_() {
    mActor->getASList()->goLimpFromHeadShotMaybe(0x3b, mPosture_d, 0);
    return true;
}

void ChangePosture::loadParams_() {
    getDynamicParam(&mPosture_d, "Posture");
}

}  // namespace uking::action
