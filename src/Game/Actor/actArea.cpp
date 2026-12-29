#include "Game/Actor/actArea.h"
#include "Game/Actor/Area/actActorObserverBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physEntityGroupFilter.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

ksys::act::BaseProc* Area::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) Area(arg);
}

inline Area::Area(const CreateArg& arg) : AreaActor(arg) {
    ksys::phys::receiverMaskEnableLayer(&mReceiverMask, ksys::phys::ContactLayer::SensorPlayer);
}

bool Area::handleActorMessage(const ksys::Message* message) {
    if (!message)
        return true;

    if (message->getType() == ksys::MessageType(0x4800001)) {
        auto* info = static_cast<ActorObserverBase::ContactLayerInfo*>(message->getUserData());
        if (!info)
            return false;

        auto* body = getBody();
        if (!body)
            return false;
        auto* collision_info = mCollisionInfo;
        if (!collision_info)
            return false;
        auto* contact_point_info = mContactPointInfo;
        if (!contact_point_info)
            return false;

        ksys::phys::receiverMaskEnableLayer(&mReceiverMask, info->layer);
        body->setSensorCustomReceiver(mReceiverMask);
        collision_info->enableLayer(info->layer);
        contact_point_info->subscribeToLayerWithMask2(info->layer);
        info->_4 = true;
        mIsContactLayerRequested = true;
        return true;
    }
    return false;
}

void Area::notifyAreaColLinkedActors() {
    if (!mMapObject || !mMapObject->getLinkData())
        return;

    for (auto& link : mMapObject->getLinkData()->mLinksToSelf.links) {
        if (link.type != ksys::map::MapLinkDefType::AreaCol)
            continue;

        if (auto* object = link.other_obj) {
            ksys::act::ActorLinkConstDataAccess accessor;
            object->getActorWithAccessor(accessor);
            sendMessage(*accessor.getMessageTransceiverId(), ksys::MessageType(0x4800002), nullptr,
                        true);
        }
    }
}

void Area::setUpColBody(ksys::phys::RigidBody* body) {
    AreaActor::setUpColBody(body);
    body->setSensorCustomReceiver(mReceiverMask);
}

void Area::setUpContactLayers() {
    if (auto* info = mCollisionInfo)
        info->enableLayer(ksys::phys::ContactLayer::SensorPlayer);
    if (auto* info = mContactPointInfo)
        info->subscribeToLayerWithMask2(ksys::phys::ContactLayer::SensorPlayer);
}

ksys::phys::ContactLayer Area::getContactLayer() {
    return ksys::phys::ContactLayer::SensorCustomReceiver;
}

}  // namespace uking::act
