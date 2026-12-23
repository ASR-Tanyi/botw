#pragma once

#include <basis/seadTypes.h>
#include <container/seadTList.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {

class Actor;

/// Links to the actors that an actor uses as parts (e.g. bullets or beams), identified by a key.
class PartsActorList {
public:
    explicit PartsActorList(Actor* actor);
    ~PartsActorList();

    void clear();

    /// Adds a part, or increments its reference count if it already exists.
    bool addPart(const sead::SafeString& key, sead::Heap* heap);
    /// Decrements the reference count of a part. When it reaches 0, the actor gets
    /// a message and the part is removed.
    bool removePart(const sead::SafeString& key);

    /// @return false if the part does not exist or if it is linked to another actor.
    bool setPartActor(const sead::SafeString& key, Actor* actor);
    bool setPartLink(const sead::SafeString& key, const BaseProcLink& link);
    bool resetPartLink(const sead::SafeString& key);
    /// Returns a dummy link if the part does not exist.
    BaseProcLink& getPartLink(const sead::SafeString& key) const;

private:
    struct Part : sead::TListNode<Part*> {
        Part() : sead::TListNode<Part*>(this) {}

        BaseProcLink link;
        s32 ref_count = 1;
        u32 key_hash = -1;
    };
    KSYS_CHECK_SIZE_NX150(Part, 0x38);

    void removeAllParts();
    Part* findPart(const sead::SafeString& key) const;

    sead::TList<Part*> mParts;
    Actor* mActor;
};
KSYS_CHECK_SIZE_NX150(PartsActorList, 0x20);

}  // namespace ksys::act
