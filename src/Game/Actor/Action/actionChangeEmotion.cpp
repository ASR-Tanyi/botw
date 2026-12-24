#include "Game/Actor/Action/actionChangeEmotion.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ChangeEmotion::ChangeEmotion(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ChangeEmotion::~ChangeEmotion() = default;

bool ChangeEmotion::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ChangeEmotion::oneShot_() {
    if (!*mIsOnlyFace_d)
        mActor->getASList()->goLimpFromHeadShotMaybe(0x37, mEmotionType_d, 0);
    mActor->getASList()->goLimpFromHeadShotMaybe(0x38, mEmotionType_d, 0);
    return true;
}

void ChangeEmotion::loadParams_() {
    getDynamicParam(&mIsOnlyFace_d, "IsOnlyFace");
    getDynamicParam(&mEmotionType_d, "EmotionType");
}

}  // namespace uking::action
