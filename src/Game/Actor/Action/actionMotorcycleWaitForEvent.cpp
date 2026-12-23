#include "Game/Actor/Action/actionMotorcycleWaitForEvent.h"
#include "Game/Actor/actMotorcycle.h"

namespace uking::action {

MotorcycleWaitForEvent::MotorcycleWaitForEvent(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MotorcycleWaitForEvent::~MotorcycleWaitForEvent() = default;

bool MotorcycleWaitForEvent::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MotorcycleWaitForEvent::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsFixed = false;
    auto* motorcycle = sead::DynamicCast<act::Motorcycle>(mActor);
    if (motorcycle && !motorcycle->isFixed()) {
        motorcycle->setRigidBodiesFixed();
        mIsFixed = true;
    }
}

void MotorcycleWaitForEvent::leave_() {
    if (!mIsFixed)
        return;
    if (auto* motorcycle = sead::DynamicCast<act::Motorcycle>(mActor))
        motorcycle->setRigidBodiesDynamic();
}

void MotorcycleWaitForEvent::loadParams_() {}

void MotorcycleWaitForEvent::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
