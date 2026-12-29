#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

struct CallArg;

/// Holds the information that is needed to start an event.
class BaseProcLinkForEvent {
public:
    BaseProcLinkForEvent();
    BaseProcLinkForEvent(const Metadata& metadata, act::Actor* actor);
    explicit BaseProcLinkForEvent(const CallArg& arg);
    virtual ~BaseProcLinkForEvent() = default;

    void init(const CallArg& arg);
    void init(act::Actor* actor, const Metadata& metadata);
    void assign(const BaseProcLinkForEvent& other);
    void reset();

    /// Returns the actor that has started the event.
    act::Actor* getActor() const;
    act::BaseProcLink& getLink() { return mLink; }
    const act::BaseProcLink& getLink() const { return mLink; }
    Metadata& getMetadata() { return mMetadata; }
    const Metadata& getMetadata() const { return mMetadata; }

    bool is178() const { return _178; }
    bool is179() const { return _179; }

private:
    /// Whether the link to the actor could be acquired (or there is no actor).
    bool mIsAcquired;
    act::BaseProcLink mLink;
    Metadata mMetadata;
    bool _178;
    bool _179;
    void* _180;
    bool _188;
    sead::Matrix34f mMtx;
    bool mHasMtx;
};
KSYS_CHECK_SIZE_NX150(BaseProcLinkForEvent, 0x1c0);

}  // namespace ksys::evt
