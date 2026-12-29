#include "Game/Actor/AI/aiAttackGrave.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

AttackGrave::AttackGrave(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AttackGrave::~AttackGrave() = default;

bool AttackGrave::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AttackGrave::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void AttackGrave::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AttackGrave::loadParams_() {}

bool AttackGrave::handleMessage_(const ksys::Message* message) {
    if (_38.receive(*message))
        return true;
    if (!_70.receive(*message))
        return false;
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_2000000);
    return true;
}

}  // namespace uking::ai
