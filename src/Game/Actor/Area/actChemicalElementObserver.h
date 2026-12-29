#pragma once

#include "Game/Actor/Area/actActorObserverBase.h"

namespace ksys::chm {
class ElementInstance;
}

namespace uking::act {

/// Observes the chemical elements that are in the area.
class ChemicalElementObserver : public ActorObserverBase {
public:
    explicit ChemicalElementObserver(ksys::act::ai::ActionBase* action);

    bool observeCollisionBody(const CollidingBodyIterator& it) override;
    bool observeContactPoint(const ContactPointIterator& it) override;
    const ContactLayers* getContactLayers() const override { return &mContactLayers; }
    bool isValidCollisionBody(const CollidingBodyIterator& it) override;
    bool isValidContactPoint(const ContactPointIterator& it) override;

    virtual bool observeElement(ksys::chm::ElementInstance* element) { return false; }

protected:
    ContactLayers mContactLayers;
    ContactLayerInfo mContactLayerInfo;
};

}  // namespace uking::act
