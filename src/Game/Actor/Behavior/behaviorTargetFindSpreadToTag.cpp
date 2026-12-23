#include "Game/Actor/Behavior/behaviorTargetFindSpreadToTag.h"

namespace uking::behavior {

TargetFindSpreadToTag::TargetFindSpreadToTag(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

TargetFindSpreadToTag::~TargetFindSpreadToTag() = default;

bool TargetFindSpreadToTag::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void TargetFindSpreadToTag::enter() {}

void TargetFindSpreadToTag::calc() {}

void TargetFindSpreadToTag::leave() {}

void TargetFindSpreadToTag::loadParams() {
    getStaticParam(&mTagName_s, "TagName");
}

}  // namespace uking::behavior
