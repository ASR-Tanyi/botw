#include "Game/Actor/Behavior/behaviorCreateBgm.h"

namespace uking::behavior {

CreateBgm::CreateBgm(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

CreateBgm::~CreateBgm() = default;

// FIXME: implement
bool CreateBgm::init_(sead::Heap* heap) {
    return true;
}

void CreateBgm::enter() {}

void CreateBgm::calc() {}

void CreateBgm::leave() {}

void CreateBgm::loadParams() {
    getStaticParam(&mBgmName_s, "BgmName");
}

}  // namespace uking::behavior
