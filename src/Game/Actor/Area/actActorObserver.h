#pragma once

#include "Game/Actor/Area/actActorObserverBase.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::act {

/// Observes the actors that are in the area.
class ActorObserver : public ActorObserverBase {
public:
    explicit ActorObserver(ksys::act::ai::ActionBase* action);

    bool observeCollisionBody(const CollidingBodyIterator& it) override;
    bool observeContactPoint(const ContactPointIterator& it) override;
    bool isValidCollisionBody(const CollidingBodyIterator& it) override;
    bool isValidContactPoint(const ContactPointIterator& it) override;
    bool isCollisionBodyActorInCollisionRange(const CollidingBodyIterator& it,
                                              const CollidingBodyIterator& begin,
                                              const CollidingBodyIterator& end) override;
    bool isCollisionBodyActorInContactRange(const CollidingBodyIterator& it,
                                            const ContactPointIterator& begin,
                                            const ContactPointIterator& end) override;
    bool isContactPointActorInContactRange(const ContactPointIterator& it,
                                           const ContactPointIterator& begin,
                                           const ContactPointIterator& end) override;
    bool isContactPointActorInCollisionRange(const ContactPointIterator& it,
                                             const CollidingBodyIterator& begin,
                                             const CollidingBodyIterator& end) override;

    /// @return true to stop observing.
    virtual bool observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) { return false; }
    virtual bool shouldIgnoreBody(ksys::phys::RigidBody* body);

private:
    bool isActorInCollisionRange(const ksys::act::ActorLinkConstDataAccess& accessor,
                                 const CollidingBodyIterator& begin,
                                 const CollidingBodyIterator& end);
    bool isActorInContactRange(const ksys::act::ActorLinkConstDataAccess& accessor,
                               const ContactPointIterator& begin, const ContactPointIterator& end);
};

}  // namespace uking::act
