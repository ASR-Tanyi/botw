#include "Game/Actor/Action/actionFlyingCharacterBlownOffDie.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

FlyingCharacterBlownOffDie::FlyingCharacterBlownOffDie(const InitArg& arg)
    : FlyingCharacterBlownOff(arg) {}

FlyingCharacterBlownOffDie::~FlyingCharacterBlownOffDie() = default;

bool FlyingCharacterBlownOffDie::init_(sead::Heap* heap) {
    return FlyingCharacterBlownOff::init_(heap);
}

void FlyingCharacterBlownOffDie::enter_(ksys::act::ai::InlineParamPack* params) {
    FlyingCharacterBlownOff::enter_(params);
    act::disableAttClientsAndTgtBodyContact(mActor);
}

void FlyingCharacterBlownOffDie::leave_() {
    FlyingCharacterBlownOff::leave_();
}

void FlyingCharacterBlownOffDie::loadParams_() {
    FlyingCharacterBlownOff::loadParams_();
}

void FlyingCharacterBlownOffDie::calc_() {
    FlyingCharacterBlownOff::calc_();
}

void FlyingCharacterBlownOffDie::onLand() {
    playAS("LargeDamage", false, 0, 0, -1.0f);
}

}  // namespace uking::action
