#include "Game/Actor/Action/actionForkAlwaysColTgOff.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSensorUtil.h"

namespace uking::action {

ForkAlwaysColTgOff::ForkAlwaysColTgOff(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkAlwaysColTgOff::~ForkAlwaysColTgOff() = default;

bool ForkAlwaysColTgOff::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkAlwaysColTgOff::enter_(ksys::act::ai::InlineParamPack* params) {
    act::setTgtBodyContactLayerSensorQueryOnly(mActor);
    mFlags.set(Flag::Changeable);
}

void ForkAlwaysColTgOff::leave_() {
    act::restoreTgtBodyContactLayer(mActor);
}

void ForkAlwaysColTgOff::loadParams_() {}

void ForkAlwaysColTgOff::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
