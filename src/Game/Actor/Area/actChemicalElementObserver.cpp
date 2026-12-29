#include "Game/Actor/Area/actChemicalElementObserver.h"
#include "KingSystem/Chemical/chmElementUserTag.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactMgr.h"

namespace uking::act {

// NON_MATCHING: the size and the pointer of the buffer are stored in a different order
ChemicalElementObserver::ChemicalElementObserver(ksys::act::ai::ActionBase* action)
    : ActorObserverBase(action), mContactLayerInfo() {
    mContactLayerInfo.layer = ksys::phys::ContactLayer::SensorChemicalElement;
    mContactLayerInfo._4 = false;
    mContactLayers.setBuffer(1, &mContactLayerInfo);
}

static ksys::chm::ElementInstance* getElement(ksys::phys::RigidBody* body) {
    if (!body || !body->getUserTag())
        return nullptr;

    auto* tag = sead::DynamicCast<ksys::chm::ElementUserTag>(body->getUserTag());
    return tag ? tag->getInstance() : nullptr;
}

bool ChemicalElementObserver::observeCollisionBody(const CollidingBodyIterator& it) {
    auto* element = getElement(it->bodies[1]);
    return observeElement(element);
}

bool ChemicalElementObserver::observeContactPoint(const ContactPointIterator& it) {
    auto* element = getElement(it.getPoint()->body_b);
    return observeElement(element);
}

bool ChemicalElementObserver::isValidCollisionBody(const CollidingBodyIterator& it) {
    return getElement(it->bodies[1]) != nullptr;
}

bool ChemicalElementObserver::isValidContactPoint(const ContactPointIterator& it) {
    return getElement(it.getPoint()->body_b) != nullptr;
}

}  // namespace uking::act
