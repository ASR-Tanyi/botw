#include "Game/Actor/AI/aiChildSelector.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

bool ChildSelector::isFailed() const {
    if (isFinished())
        return false;
    if (getCurrentChild()->isFailed())
        return true;
    if (*mIsNoChildForceEnd_s)
        return !mActor->getConnectedCalcChild();
    return false;
}

ChildSelector::ChildSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ChildSelector::~ChildSelector() = default;

bool ChildSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ChildSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void ChildSelector::calc_() {
    ksys::act::ai::Ai::calc_();
}

void ChildSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ChildSelector::loadParams_() {
    getStaticParam(&mIsNoChildForceEnd_s, "IsNoChildForceEnd");
    getStaticParam(&mIsCheckEveryFrame_s, "IsCheckEveryFrame");
}

}  // namespace uking::ai
