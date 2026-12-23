#include "Game/Actor/Behavior/behaviorOffOcculutionCulling.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

OffOcculutionCulling::OffOcculutionCulling(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

OffOcculutionCulling::~OffOcculutionCulling() = default;

bool OffOcculutionCulling::init_(sead::Heap* heap) {
    return true;
}

void OffOcculutionCulling::enter() {
    if (auto* x = mActor->get598())
        x->_14.reset(0x2000000);
}

void OffOcculutionCulling::calc() {
    if (auto* x = mActor->get598())
        x->_14.reset(0x2000000);
}

void OffOcculutionCulling::leave() {
    if (auto* x = mActor->get598())
        x->_14.set(0x2000000);
}

void OffOcculutionCulling::loadParams() {}

}  // namespace uking::behavior
