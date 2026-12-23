#include "Game/Actor/actFlyHeightMinCheck.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::act {

FlyHeightMinCheck::FlyHeightMinCheck(ksys::act::ai::ActionBase* action) : mAction(action) {}

FlyHeightMinCheck::~FlyHeightMinCheck() = default;

void FlyHeightMinCheck::reset() {
    mUpdateTimer = 0;
    mMinHeight = -100.0f;
}

void FlyHeightMinCheck::resetOnLeave() {}

void FlyHeightMinCheck::loadParams() {
    mAction->getStaticParam(&mFlyHeightMin_s, "FlyHeightMin");
}

}  // namespace uking::act
