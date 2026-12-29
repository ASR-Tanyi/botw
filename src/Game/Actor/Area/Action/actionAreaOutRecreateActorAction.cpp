#include "Game/Actor/Area/Action/actionAreaOutRecreateActorAction.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace uking::action {

AreaOutRecreateActorAction::AreaOutRecreateActorAction(const InitArg& arg) : AreaActionBase(arg) {}

AreaOutRecreateActorAction::~AreaOutRecreateActorAction() {
    mContactLayers.freeBuffer();
}

bool AreaOutRecreateActorAction::init_(sead::Heap* heap) {
    mContactLayers.tryAllocBuffer(2, heap);
    if (!mContactLayers.isBufferReady())
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorObject;
    mContactLayers[1].layer = ksys::phys::ContactLayer::SensorSmallObject;
    return true;
}

void AreaOutRecreateActorAction::preObserve() {
    mNumObservedObjects = 0;
}

bool AreaOutRecreateActorAction::observeActor(const ksys::act::ActorLinkConstDataAccess& accessor) {
    if (!mActor || !mActor->getMapObject() || !mActor->getMapObject()->getLinkData())
        return true;

    for (const auto& link : mActor->getMapObject()->getLinkData()->mLinksOther.links) {
        if (link.type != ksys::map::MapLinkDefType::Recreate)
            continue;

        auto* object = link.other_obj;
        if (!object)
            continue;

        if (object == accessor.getMapObject()) {
            mObservedObjectIndices[mNumObservedObjects] = object->getIdx();
            ++mNumObservedObjects;
            break;
        }
    }
    return mNumObservedObjects >= mObservedObjectIndices.size();
}

void AreaOutRecreateActorAction::postObserve() {
    auto* actor = mActor;
    if (!actor || !actor->getMapObject() || !actor->getMapObject()->getLinkData())
        return;

    for (const auto& link : actor->getMapObject()->getLinkData()->mLinksOther.links) {
        if (link.type != ksys::map::MapLinkDefType::Recreate)
            continue;

        auto* object = link.other_obj;
        if (!object)
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        object->getActorWithAccessor(accessor);
        if (accessor.hasProc() && accessor.isStateCalc()) {
            bool observed = false;
            for (s32 i = 0; i < mNumObservedObjects; ++i) {
                if (mObservedObjectIndices[i] == object->getIdx()) {
                    observed = true;
                    break;
                }
            }
            if (!observed)
                actor->sub_71011DA808(accessor);
        }
    }
}

}  // namespace uking::action
