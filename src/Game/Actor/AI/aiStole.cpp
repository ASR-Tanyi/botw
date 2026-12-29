#include "Game/Actor/AI/aiStole.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

Stole::Stole(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void Stole::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void Stole::calc_() {}

bool Stole::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x8000024)) {
        if (mActor)
            mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_20000000);
        return true;
    }
    return false;
}

}  // namespace uking::ai
