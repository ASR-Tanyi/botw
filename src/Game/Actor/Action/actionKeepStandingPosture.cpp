#include "Game/Actor/Action/actionKeepStandingPosture.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

KeepStandingPosture::KeepStandingPosture(const InitArg& arg) : ksys::act::ai::Action(arg) {}

KeepStandingPosture::~KeepStandingPosture() = default;

bool KeepStandingPosture::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void KeepStandingPosture::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->setFlag(ksys::act::Actor::ActorFlag::_3a, true);
}

void KeepStandingPosture::leave_() {
    ksys::act::ai::Action::leave_();
}

void KeepStandingPosture::loadParams_() {}

void KeepStandingPosture::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
