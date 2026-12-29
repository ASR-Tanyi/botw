#include "Game/Actor/Area/actActorObserver.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/System/physContactMgr.h"

namespace uking::act {

ActorObserver::ActorObserver(ksys::act::ai::ActionBase* action) : ActorObserverBase(action) {}

bool ActorObserver::observeCollisionBody(const CollidingBodyIterator& it) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireBodyActor(&accessor, it->bodies[1]);
    return observeActor(accessor);
}

bool ActorObserver::observeContactPoint(const ContactPointIterator& it) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireBodyActor(&accessor, it.getPoint()->body_b);
    return observeActor(accessor);
}

bool ActorObserver::isValidCollisionBody(const CollidingBodyIterator& it) {
    if (shouldIgnoreBody(it->bodies[1]))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireBodyActor(&accessor, it->bodies[1]);
    return accessor.hasProc();
}

bool ActorObserver::isValidContactPoint(const ContactPointIterator& it) {
    if (shouldIgnoreBody(it.getPoint()->body_b))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireBodyActor(&accessor, it.getPoint()->body_b);
    return accessor.hasProc();
}

bool ActorObserver::isCollisionBodyActorInCollisionRange(const CollidingBodyIterator& it,
                                                         const CollidingBodyIterator& begin,
                                                         const CollidingBodyIterator& end) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireBodyActor(&accessor, it->bodies[1]);
    return isActorInCollisionRange(accessor, begin, end);
}

bool ActorObserver::isActorInCollisionRange(const ksys::act::ActorLinkConstDataAccess& accessor,
                                            const CollidingBodyIterator& begin,
                                            const CollidingBodyIterator& end) {
    for (auto it = begin; it != end; ++it) {
        if (ActorObserver::isValidCollisionBody(it)) {
            ksys::act::ActorLinkConstDataAccess other;
            ksys::act::acquireBodyActor(&other, it->bodies[1]);
            if (accessor.getProc() == other.getProc())
                return true;
        }
    }
    return false;
}

bool ActorObserver::isCollisionBodyActorInContactRange(const CollidingBodyIterator& it,
                                                       const ContactPointIterator& begin,
                                                       const ContactPointIterator& end) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireBodyActor(&accessor, it->bodies[1]);
    return isActorInContactRange(accessor, begin, end);
}

bool ActorObserver::isActorInContactRange(const ksys::act::ActorLinkConstDataAccess& accessor,
                                          const ContactPointIterator& begin,
                                          const ContactPointIterator& end) {
    for (auto it = begin; it != end; ++it) {
        if (ActorObserver::isValidContactPoint(it)) {
            ksys::act::ActorLinkConstDataAccess other;
            ksys::act::acquireBodyActor(&other, it.getPoint()->body_b);
            if (accessor.getProc() == other.getProc())
                return true;
        }
    }
    return false;
}

bool ActorObserver::isContactPointActorInContactRange(const ContactPointIterator& it,
                                                      const ContactPointIterator& begin,
                                                      const ContactPointIterator& end) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireBodyActor(&accessor, it.getPoint()->body_b);
    return isActorInContactRange(accessor, begin, end);
}

bool ActorObserver::isContactPointActorInCollisionRange(const ContactPointIterator& it,
                                                        const CollidingBodyIterator& begin,
                                                        const CollidingBodyIterator& end) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireBodyActor(&accessor, it.getPoint()->body_b);
    return isActorInCollisionRange(accessor, begin, end);
}

bool ActorObserver::shouldIgnoreBody(ksys::phys::RigidBody* body) {
    return body ? ksys::act::isPlayerNonAreaSensorBody(body) : false;
}

}  // namespace uking::act
