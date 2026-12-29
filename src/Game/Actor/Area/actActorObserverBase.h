#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/physDefines.h"

namespace ksys {
class Message;
}

namespace ksys::act {
class ActorLinkConstDataAccess;
namespace ai {
class ActionBase;
}
}  // namespace ksys::act

namespace uking::act {

/// Used by area actions to observe everything that is inside of the area of their actor.
class ActorObserverBase {
public:
    struct ContactLayerInfo {
        ~ContactLayerInfo() {}

        ksys::phys::ContactLayer layer = ksys::phys::ContactLayer::SensorEnd;
        bool _4 = false;
    };

    using ContactLayers = sead::Buffer<ContactLayerInfo>;
    using CollidingBodyIterator = ksys::phys::CollisionInfo::Iterator;
    using ContactPointIterator = ksys::phys::ContactPointInfo::Iterator;

    explicit ActorObserverBase(ksys::act::ai::ActionBase* action);
    virtual ~ActorObserverBase() {}

    virtual void preObserve() {}
    /// @return true to stop observing.
    virtual bool observeCollisionBody(const CollidingBodyIterator& it);
    /// @return true to stop observing.
    virtual bool observeContactPoint(const ContactPointIterator& it);
    virtual void postObserve() {}
    /// Returns the contact layers that have to be enabled for the area.
    virtual const ContactLayers* getContactLayers() const { return nullptr; }
    virtual bool isValidCollisionBody(const CollidingBodyIterator& it);
    virtual bool isValidContactPoint(const ContactPointIterator& it);
    virtual bool isCollisionBodyActorInCollisionRange(const CollidingBodyIterator& it,
                                                      const CollidingBodyIterator& begin,
                                                      const CollidingBodyIterator& end) {
        return false;
    }
    virtual bool isCollisionBodyActorInContactRange(const CollidingBodyIterator& it,
                                                    const ContactPointIterator& begin,
                                                    const ContactPointIterator& end) {
        return false;
    }
    virtual bool isContactPointActorInContactRange(const ContactPointIterator& it,
                                                   const ContactPointIterator& begin,
                                                   const ContactPointIterator& end) {
        return false;
    }
    virtual bool isContactPointActorInCollisionRange(const ContactPointIterator& it,
                                                     const CollidingBodyIterator& begin,
                                                     const CollidingBodyIterator& end) {
        return false;
    }
    virtual bool shouldSkipCollisionBodyForPreviousAreas(const CollidingBodyIterator& it,
                                                         s32 area_idx);
    virtual bool shouldSkipContactPointForPreviousAreas(const ContactPointIterator& it,
                                                        s32 area_idx);

    void enterAndResetContactLayersSent();
    void calc();
    bool handleMessage(const ksys::Message* message);

protected:
    void reportMissingAreaColLink();
    void sendContactLayers();
    void observe();
    /// Gets the next area collision actor that is linked to the actor.
    /// @return the index of the link or -1 if there is none.
    s32 getAreaCol(ksys::act::ActorLinkConstDataAccess* accessor, s32 previous_idx) const;

    ksys::act::ai::ActionBase* mAction;
    bool mContactLayersSent = false;
    bool mContactLayersReset = false;
};

}  // namespace uking::act
