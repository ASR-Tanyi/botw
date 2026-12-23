#include "Game/Actor/Behavior/behaviorYunBoIconInfo.h"

namespace uking::behavior {

YunBoIconInfo::YunBoIconInfo(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

YunBoIconInfo::~YunBoIconInfo() = default;

bool YunBoIconInfo::init_(sead::Heap* heap) {
    return true;
}

void YunBoIconInfo::enter() {}

// FIXME: implement
void YunBoIconInfo::calc() {}

void YunBoIconInfo::leave() {}

void YunBoIconInfo::loadParams() {
    getStaticParam(&mType_s, "Type");
    getStaticParam(&mVisible_s, "Visible");
}

}  // namespace uking::behavior
