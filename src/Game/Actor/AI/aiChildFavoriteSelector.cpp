#include "Game/Actor/AI/aiChildFavoriteSelector.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::ai {

ChildFavoriteSelector::ChildFavoriteSelector(const InitArg& arg) : ChildSelector(arg) {}

ChildFavoriteSelector::~ChildFavoriteSelector() = default;

bool ChildFavoriteSelector::init_(sead::Heap* heap) {
    return ChildSelector::init_(heap);
}

void ChildFavoriteSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    ChildSelector::enter_(params);
}

void ChildFavoriteSelector::calc_() {
    ChildSelector::calc_();
}

void ChildFavoriteSelector::leave_() {
    ChildSelector::leave_();
}

bool ChildFavoriteSelector::isFavoriteTarget(ksys::act::BaseProcLink* target) {
    return act::isFavoriteEatTarget(mActor, target);
}

void ChildFavoriteSelector::loadParams_() {
    ChildSelector::loadParams_();
}

}  // namespace uking::ai
