#include "Game/Actor/Action/actionMotorcycleDisappear.h"
#include "Game/Actor/actMotorcycle.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::action {

MotorcycleDisappear::MotorcycleDisappear(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MotorcycleDisappear::~MotorcycleDisappear() = default;

bool MotorcycleDisappear::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MotorcycleDisappear::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::xlink::xlinkSearchAndEmit(mActor, mDisappearEffectName_d.cstr(),
                                    ksys::xlink::LinkType::Both, nullptr);
    if (auto* motorcycle = sead::DynamicCast<act::Motorcycle>(mActor))
        motorcycle->fadeOutEngineSound();
    mFramesMaybe = 0;
}

void MotorcycleDisappear::leave_() {
    if (auto* motorcycle = sead::DynamicCast<act::Motorcycle>(mActor)) {
        motorcycle->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_20);
        motorcycle->setWarpEffectValueMaybe(1.0f);
    }
}

void MotorcycleDisappear::loadParams_() {
    getStaticParam(&mModelWarpEffectFrames_s, "ModelWarpEffectFrames");
    getDynamicParam(&mDisappearEffectName_d, "DisappearEffectName");
}

void MotorcycleDisappear::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
