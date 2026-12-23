#include "Game/Actor/Behavior/behaviorSetStaticSystemGroupHandler.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::behavior {

SetStaticSystemGroupHandler::SetStaticSystemGroupHandler(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetStaticSystemGroupHandler::~SetStaticSystemGroupHandler() = default;

bool SetStaticSystemGroupHandler::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetStaticSystemGroupHandler::enter() {}

void SetStaticSystemGroupHandler::calc() {}

void SetStaticSystemGroupHandler::leave() {
    if (!*mOnLeaveReset_s)
        return;

    if (auto* physics = mActor->getPhysics()) {
        physics->setGroupHandler(physics->getOwnGroupHandler(ksys::phys::ContactLayerType::Entity));
        physics->setGroupHandler(physics->getOwnGroupHandler(ksys::phys::ContactLayerType::Sensor));
    }
}

void SetStaticSystemGroupHandler::loadParams() {
    getStaticParam(&mType_s, "Type");
    getStaticParam(&mOnLeaveReset_s, "OnLeaveReset");
}

}  // namespace uking::behavior
