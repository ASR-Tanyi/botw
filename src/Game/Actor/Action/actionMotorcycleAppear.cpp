#include "Game/Actor/Action/actionMotorcycleAppear.h"
#include "Game/Actor/actMotorcycle.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::action {

MotorcycleAppear::MotorcycleAppear(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MotorcycleAppear::~MotorcycleAppear() = default;

bool MotorcycleAppear::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MotorcycleAppear::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::xlink::xlinkSearchAndEmit(mActor, "DLC2_Bike_WarpAppear", ksys::xlink::LinkType::Both,
                                    nullptr);
    if (auto* motorcycle = sead::DynamicCast<act::Motorcycle>(mActor)) {
        motorcycle->showMaybe();
        motorcycle->resetSounds();
    }
    mFramesMaybe = 0;
}

void MotorcycleAppear::leave_() {
    if (auto* motorcycle = sead::DynamicCast<act::Motorcycle>(mActor))
        mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_20);
}

void MotorcycleAppear::loadParams_() {
    getStaticParam(&mHideFrames_s, "HideFrames");
    getStaticParam(&mModelWarpEffectFrames_s, "ModelWarpEffectFrames");
    getStaticParam(&mEndFrames_s, "EndFrames");
}

void MotorcycleAppear::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
