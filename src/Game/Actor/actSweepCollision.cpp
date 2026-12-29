#include "Game/Actor/actSweepCollision.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::act {

ksys::act::BaseProc* SweepCollision::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) SweepCollision(arg);
}

void SweepCollision::setUpContactLayers() {
    if (auto* info = mCollisionInfo)
        info->enableLayer(ksys::phys::ContactLayer::EntityPlayer);
    if (auto* info = mContactPointInfo)
        info->subscribeToLayer(ksys::phys::ContactLayer::EntityPlayer);
}

ksys::phys::ContactLayer SweepCollision::getContactLayer() {
    return ksys::phys::ContactLayer::EntityGround;
}

}  // namespace uking::act
