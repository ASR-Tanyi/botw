#include "Game/Actor/AI/aiTargetDynamicActorPos.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

TargetDynamicActorPos::TargetDynamicActorPos(const InitArg& arg) : TargetActorPos(arg) {}

TargetDynamicActorPos::~TargetDynamicActorPos() = default;

bool TargetDynamicActorPos::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetDynamicActorPos::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetDynamicActorPos::calc_() {
    TargetActorPos::calc_();
}

void TargetDynamicActorPos::leave_() {
    TargetActorPos::leave_();
}

void TargetDynamicActorPos::getTargetPos(sead::Vector3f* pos) {
    if (mTargetActor_d->hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mTargetActor_d, &accessor);
        accessor.getActorMtx().getTranslation(*pos);
    } else {
        pos->set(sead::Vector3f::zero);
    }
}

void TargetDynamicActorPos::loadParams_() {
    TargetActorPos::loadParams_();
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
