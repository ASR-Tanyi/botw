#include "Game/Actor/Area/actActorObserverBase.h"
#include <prim/seadStringBuilder.h>
#include "Game/Actor/actArea.h"
#include "Game/Actor/actAreaActor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

ActorObserverBase::ActorObserverBase(ksys::act::ai::ActionBase* action) : mAction(action) {}

void ActorObserverBase::enterAndResetContactLayersSent() {
    reportMissingAreaColLink();
    mContactLayersSent = false;
}

void ActorObserverBase::reportMissingAreaColLink() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (getAreaCol(&accessor, -1) >= 0)
        return;

    auto* actor = mAction ? mAction->getActor() : nullptr;
    if (!actor)
        return;

    sead::FixedSafeString<64> name;
    sead::FixedSafeString<64> unique_name;
    ksys::act::getPlacementNameAndUniqueName(mAction->getActor(), &name, &unique_name);
    const auto& mtx = actor->getMtx();
    const sead::FormatFixedSafeString<128> message("このアクタの座標(%f,%f,%f)", mtx(0, 3),
                                                   mtx(1, 3), mtx(2, 3));
}

void ActorObserverBase::calc() {
    sendContactLayers();
    preObserve();
    observe();
    postObserve();
}

static inline void requestContactLayer(ksys::act::ai::ActionBase* action,
                                       const ksys::MesTransceiverId& id,
                                       const ActorObserverBase::ContactLayerInfo& info) {
    action->sendMessage(id, ksys::MessageType(0x4800001),
                        const_cast<ActorObserverBase::ContactLayerInfo*>(&info));
}

// NON_MATCHING: the pointer to the current layer is incremented one instruction too early
void ActorObserverBase::sendContactLayers() {
    if (mContactLayersSent && !mContactLayersReset)
        return;
    if (!mAction)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    s32 i = getAreaCol(&accessor, -1);
    while (i >= 0) {
        if (accessor.hasProc()) {
            if (const auto* layers = getContactLayers()) {
                const auto* id = accessor.getMessageTransceiverId();
                for (auto& layer : *layers)
                    requestContactLayer(mAction, *id, layer);
            }
        }
        i = getAreaCol(&accessor, i);
    }
    mContactLayersSent = true;
    mContactLayersReset = false;
}

void ActorObserverBase::observe() {
    ksys::act::ActorLinkConstDataAccess accessor;
    s32 i = getAreaCol(&accessor, -1);
    while (i >= 0) {
        if (accessor.hasProc() && !accessor.isDeletedOrDeleting()) {
            auto* collision_info = AreaActor::getCollisionInfoMaybe(accessor);
            if (collision_info) {
                const auto begin = collision_info->begin();
                for (auto it = begin; it.isValid(); ++it) {
                    if (isValidCollisionBody(it) &&
                        !isCollisionBodyActorInCollisionRange(it, begin, it) &&
                        !shouldSkipCollisionBodyForPreviousAreas(it, i) &&
                        observeCollisionBody(it)) {
                        return;
                    }
                }
            }

            auto* contact_point_info = AreaActor::getContactPointInfoMaybe(accessor);
            if (contact_point_info) {
                const auto begin = contact_point_info->begin();
                if (collision_info) {
                    const auto collision_begin = collision_info->begin();
                    const auto collision_end = collision_info->end();
                    for (auto it = begin, end = contact_point_info->end(); it != end; ++it) {
                        if (isValidContactPoint(it) &&
                            !isContactPointActorInCollisionRange(it, collision_begin,
                                                                 collision_end) &&
                            !isContactPointActorInContactRange(it, begin, it) &&
                            !shouldSkipContactPointForPreviousAreas(it, i) &&
                            observeContactPoint(it)) {
                            return;
                        }
                    }
                } else {
                    for (auto it = begin, end = contact_point_info->end(); it != end; ++it) {
                        if (isValidContactPoint(it) &&
                            !isContactPointActorInContactRange(it, begin, it) &&
                            !shouldSkipContactPointForPreviousAreas(it, i) &&
                            observeContactPoint(it)) {
                            return;
                        }
                    }
                }
            }
        }
        i = getAreaCol(&accessor, i);
    }
}

s32 ActorObserverBase::getAreaCol(ksys::act::ActorLinkConstDataAccess* accessor,
                                  s32 previous_idx) const {
    if (!accessor || !mAction || !mAction->getActor() || !mAction->getActor()->getMapObject())
        return -1;

    auto* link_data = mAction->getActor()->getMapObject()->getLinkData();
    if (!link_data)
        return -1;

    const s32 num_links = link_data->mLinksOther.links.size();
    for (s32 i = previous_idx < 0 ? 0 : previous_idx + 1; i < num_links; ++i) {
        const auto& link = link_data->mLinksOther.links[i];
        if (link.type == ksys::map::MapLinkDefType::AreaCol && link.other_obj) {
            link.other_obj->getActorWithAccessor(*accessor);
            if (sead::IsDerivedFrom<Area>(accessor->getProc()))
                return i;
            accessor->acquire(nullptr);
        }
    }
    return -1;
}

bool ActorObserverBase::handleMessage(const ksys::Message* message) {
    if (!message)
        return true;

    if (message->getType() == ksys::MessageType(0x4800002)) {
        mContactLayersReset = true;
        return true;
    }
    return false;
}

bool ActorObserverBase::shouldSkipCollisionBodyForPreviousAreas(const CollidingBodyIterator& it,
                                                                s32 area_idx) {
    ksys::act::ActorLinkConstDataAccess accessor;
    for (s32 i = getAreaCol(&accessor, -1); i >= 0 && i < area_idx; i = getAreaCol(&accessor, i)) {
        if (!accessor.hasProc() || accessor.isDeletedOrDeleting())
            continue;

        if (auto* info = AreaActor::getCollisionInfoMaybe(accessor)) {
            if (isCollisionBodyActorInCollisionRange(it, info->begin(), info->end()))
                return true;
        }
        if (auto* info = AreaActor::getContactPointInfoMaybe(accessor)) {
            if (isCollisionBodyActorInContactRange(it, info->begin(), info->end()))
                return true;
        }
    }
    return false;
}

bool ActorObserverBase::shouldSkipContactPointForPreviousAreas(const ContactPointIterator& it,
                                                               s32 area_idx) {
    ksys::act::ActorLinkConstDataAccess accessor;
    for (s32 i = getAreaCol(&accessor, -1); i >= 0 && i < area_idx; i = getAreaCol(&accessor, i)) {
        if (!accessor.hasProc() || accessor.isDeletedOrDeleting())
            continue;

        if (auto* info = AreaActor::getCollisionInfoMaybe(accessor)) {
            if (isContactPointActorInCollisionRange(it, info->begin(), info->end()))
                return true;
        }
        if (auto* info = AreaActor::getContactPointInfoMaybe(accessor)) {
            if (isContactPointActorInContactRange(it, info->begin(), info->end()))
                return true;
        }
    }
    return false;
}

bool ActorObserverBase::observeCollisionBody(const CollidingBodyIterator& it) {
    return false;
}

bool ActorObserverBase::observeContactPoint(const ContactPointIterator& it) {
    return false;
}

bool ActorObserverBase::isValidCollisionBody(const CollidingBodyIterator& it) {
    return true;
}

bool ActorObserverBase::isValidContactPoint(const ContactPointIterator& it) {
    return true;
}

}  // namespace uking::act
