#include "Game/Actor/Behavior/behaviorDisableContactLayer.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::behavior {

DisableContactLayer::DisableContactLayer(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

DisableContactLayer::~DisableContactLayer() = default;

// FIXME: implement
bool DisableContactLayer::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void DisableContactLayer::enter() {}

void DisableContactLayer::calc() {}

// FIXME: implement
void DisableContactLayer::leave() {}

void DisableContactLayer::loadParams() {
    getStaticParam(&mLayerNameToDisable_s, "LayerNameToDisable");
    getStaticParam(&mIgnoreContactPoint_s, "IgnoreContactPoint");
}

bool DisableContactLayer::ContactCallback::invoke(
    ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
    const ksys::phys::ContactPointInfo::Event& event) {
    if (event.body && s32(event.body->getContactLayer()) == s32(layer))
        return false;
    return true;
}

}  // namespace uking::behavior
