#include "Game/Actor/Behavior/behaviorSiteBossSetFlinchFlag.h"

namespace uking::behavior {

SiteBossSetFlinchFlag::SiteBossSetFlinchFlag(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SiteBossSetFlinchFlag::~SiteBossSetFlinchFlag() = default;

bool SiteBossSetFlinchFlag::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SiteBossSetFlinchFlag::enter() {}

void SiteBossSetFlinchFlag::calc() {}

// FIXME: implement
void SiteBossSetFlinchFlag::leave() {}

void SiteBossSetFlinchFlag::loadParams() {}

}  // namespace uking::behavior
