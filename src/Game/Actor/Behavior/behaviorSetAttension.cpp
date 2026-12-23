#include "Game/Actor/Behavior/behaviorSetAttension.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::behavior {

SetAttension::SetAttension(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SetAttension::~SetAttension() = default;

bool SetAttension::init_(sead::Heap* heap) {
    return true;
}

void SetAttension::enter() {
    switch (*mSetState_s) {
    case 0:
    case 2:
        ksys::act::disableAttClient(mActor, mAttKey_s);
        break;
    case 1:
    case 3:
        ksys::act::enableAttClient(mActor, mAttKey_s);
        break;
    default:
        break;
    }
}

void SetAttension::calc() {}

void SetAttension::leave() {
    switch (*mSetState_s) {
    case 0:
        ksys::act::enableAttClient(mActor, mAttKey_s);
        break;
    case 1:
        ksys::act::disableAttClient(mActor, mAttKey_s);
        break;
    default:
        break;
    }
}

void SetAttension::loadParams() {
    getStaticParam(&mSetState_s, "SetState");
    getStaticParam(&mAttKey_s, "AttKey");
}

}  // namespace uking::behavior
