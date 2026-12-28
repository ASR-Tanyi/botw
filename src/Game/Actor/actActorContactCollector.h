#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actBodyHitList.h"
#include "KingSystem/ActorSystem/actActorContactCollectorBase.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A contact with the ground or with something steep.
// TODO: incomplete
struct GroundContact {
    sead::Vector3f pos;
    u8 _c[0x18 - 0xc];
    ksys::act::BaseProcLink actor_link;
    u8 _28[0x58 - 0x28];
};
KSYS_CHECK_SIZE_NX150(GroundContact, 0x58);

// TODO: figure out why these are two classes
class ActorSteepContactList {
public:
    virtual ~ActorSteepContactList();

    void clear();
    s32 getNum() const { return mNum; }
    GroundContact& get(s32 idx) { return mContacts[idx]; }

protected:
    sead::SafeArray<GroundContact, 8> mContacts;
    s32 mNum = 0;
};
KSYS_CHECK_SIZE_NX150(ActorSteepContactList, 0x2d0);

class ActorOnGroundContactList {
public:
    virtual ~ActorOnGroundContactList();

    void clear();
    s32 getNum() const { return mNum; }
    GroundContact& get(s32 idx) { return mContacts[idx]; }

protected:
    sead::SafeArray<GroundContact, 8> mContacts;
    s32 mNum = 0;
};
KSYS_CHECK_SIZE_NX150(ActorOnGroundContactList, 0x2d0);

/// Collects the contacts between the bodies of an actor and other bodies.
// TODO: incomplete
class ActorContactCollector : public ksys::act::ActorContactCollectorBase {
    SEAD_RTTI_OVERRIDE(ActorContactCollector, ksys::act::ActorContactCollectorBase)
public:
    explicit ActorContactCollector(ksys::act::Actor* actor) : ActorContactCollectorBase(actor) {}
    ~ActorContactCollector() override = default;

    // FIXME: figure out the parameters
    bool init(sead::Heap* heap, void* a2) override;
    void reset() override;
    void free() override;
    void m7() override {}
    void update() override;
    /// @return true
    bool clearBodyHitsAndReturnTrue() override;
    void clearBodyHits() override;

    bool hasSteepContacts() const;
    s32 getNumSteepContacts() const;
    bool hasOnGroundContacts() const;
    s32 getNumOnGroundContacts() const;
    bool hasBodyHits() const;
    s32 getNumBodyHits() const;
    bool hasBodyHitCollision() const;
    /// These return null if the actor does not have such a list.
    GroundContact* getSteepContact(s32 idx) const;
    GroundContact* getOnGroundContact(s32 idx) const;
    BodyHit* getBodyHit(s32 idx) const;

private:
    /* 0x10 */ ActorSteepContactList* mSteepContacts = nullptr;
    /* 0x18 */ ActorOnGroundContactList* mOnGroundContacts = nullptr;
    /* 0x20 */ BodyHitList* mBodyHits = nullptr;
    /* 0x28 */ s32 _28 = 0;
    /* 0x30 */ void* _30 = nullptr;
    /* 0x38 */ s32 _38 = 0;
    /* 0x40 */ void* _40 = nullptr;
};
KSYS_CHECK_SIZE_NX150(ActorContactCollector, 0x48);

}  // namespace uking::act
