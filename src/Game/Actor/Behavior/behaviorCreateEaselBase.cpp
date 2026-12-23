#include "Game/Actor/Behavior/behaviorCreateEaselBase.h"

namespace uking::behavior {

CreateEaselBase::CreateEaselBase(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

CreateEaselBase::~CreateEaselBase() = default;

// FIXME: implement
bool CreateEaselBase::init_(sead::Heap* heap) {
    return true;
}

void CreateEaselBase::enter() {}

// FIXME: implement
void CreateEaselBase::calc() {}

void CreateEaselBase::leave() {}

void CreateEaselBase::loadParams() {
    getStaticParam(&mIsNoSystemDelete_s, "IsNoSystemDelete");
    getStaticParam(&mActorName_s, "ActorName");
    getStaticParam(&mOffset_s, "Offset");
}

}  // namespace uking::behavior
