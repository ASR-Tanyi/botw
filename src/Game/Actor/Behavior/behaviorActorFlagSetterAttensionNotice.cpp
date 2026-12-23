#include "Game/Actor/Behavior/behaviorActorFlagSetterAttensionNotice.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

ActorFlagSetterAttensionNotice::ActorFlagSetterAttensionNotice(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

ActorFlagSetterAttensionNotice::~ActorFlagSetterAttensionNotice() = default;

bool ActorFlagSetterAttensionNotice::init_(sead::Heap* heap) {
    return true;
}

void ActorFlagSetterAttensionNotice::enter() {
    using Flag = ksys::act::Actor::ActorFlag2;
    switch (*mMode_s) {
    case 0:
        mActor->getActorFlags2().change(Flag::_1000000, *mSetValue_s);
        break;
    case 2:
        mActor->getActorFlags2().change(Flag::_1000000, *mSetValue_s);
        [[fallthrough]];
    case 1:
        mActor->getActorFlags2().change(Flag::_2000000, *mSetValue_s);
        break;
    default:
        break;
    }
}

void ActorFlagSetterAttensionNotice::calc() {}

void ActorFlagSetterAttensionNotice::leave() {}

void ActorFlagSetterAttensionNotice::loadParams() {
    getStaticParam(&mMode_s, "Mode");
    getStaticParam(&mSetValue_s, "SetValue");
}

}  // namespace uking::behavior
