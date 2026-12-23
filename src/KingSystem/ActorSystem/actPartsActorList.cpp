#include "KingSystem/ActorSystem/actPartsActorList.h"
#include <codec/seadHashCRC32.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace ksys::act {

PartsActorList::PartsActorList(Actor* actor) : mActor(actor) {}

inline void PartsActorList::removeAllParts() {
    for (auto& node : mParts.robustRange()) {
        ActorLinkConstDataAccess accessor;
        acquireActor(&node.mData->link, &accessor);
        auto* part = node.mData;
        mParts.erase(&node);
        delete part;
    }
}

PartsActorList::~PartsActorList() {
    mActor = nullptr;
    removeAllParts();
}

void PartsActorList::clear() {
    removeAllParts();
}

inline PartsActorList::Part* PartsActorList::findPart(const sead::SafeString& key) const {
    const u32 hash = sead::HashCRC32::calcStringHash(key);
    for (auto* part : mParts) {
        if (part->key_hash == hash)
            return part;
    }
    return nullptr;
}

bool PartsActorList::addPart(const sead::SafeString& key, sead::Heap* heap) {
    if (auto* part = findPart(key)) {
        ++part->ref_count;
        return true;
    }

    auto* part = new (heap) Part;
    if (!part)
        return false;

    part->key_hash = sead::HashCRC32::calcStringHash(key);
    mParts.pushBack(part);
    return true;
}

bool PartsActorList::removePart(const sead::SafeString& key) {
    auto* part = findPart(key);
    if (!part)
        return false;

    --part->ref_count;
    if (part->ref_count == 0) {
        ActorLinkConstDataAccess accessor;
        if (acquireActor(&part->link, &accessor)) {
            mActor->sendMessage(*accessor.getMessageTransceiverId(), MessageType(0x300000f),
                                nullptr, false);
        }
        mParts.erase(part);
        delete part;
    }
    return true;
}

bool PartsActorList::setPartActor(const sead::SafeString& key, Actor* actor) {
    auto* part = findPart(key);
    if (!part)
        return false;

    if (part->link.hasProc() && !part->link.hasProcById(actor)) {
        ActorLinkConstDataAccess accessor;
        acquireActor(&part->link, &accessor);
        return false;
    }

    part->link.acquire(actor, false);
    return true;
}

bool PartsActorList::setPartLink(const sead::SafeString& key, const BaseProcLink& link) {
    auto* part = findPart(key);
    if (!part)
        return false;

    if (part->link.hasProc() && part->link != link) {
        ActorLinkConstDataAccess accessor;
        acquireActor(&part->link, &accessor);
        return false;
    }

    part->link = link;
    return true;
}

bool PartsActorList::resetPartLink(const sead::SafeString& key) {
    auto* part = findPart(key);
    if (!part)
        return false;
    part->link.reset();
    return true;
}

BaseProcLink& PartsActorList::getPartLink(const sead::SafeString& key) const {
    auto* part = findPart(key);
    if (!part)
        return getDummyBaseProcLink();
    return part->link;
}

}  // namespace ksys::act
