#include "Game/Actor/AI/aiTargetHomeDir.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

TargetHomeDir::TargetHomeDir(const InitArg& arg) : TargetActorPos(arg) {}

TargetHomeDir::~TargetHomeDir() = default;

bool TargetHomeDir::init_(sead::Heap* heap) {
    return TargetActorPos::init_(heap);
}

void TargetHomeDir::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetActorPos::enter_(params);
}

void TargetHomeDir::calc_() {
    TargetActorPos::calc_();
}

void TargetHomeDir::leave_() {
    TargetActorPos::leave_();
}

void TargetHomeDir::getTargetPos(sead::Vector3f* pos) {
    mActor->getMtx().getTranslation(*pos);
    sead::Matrix34f home_mtx;
    mActor->getHomeMtx(&home_mtx);
    *pos += home_mtx.getBase(2) * 3.0f;
}

void TargetHomeDir::loadParams_() {
    TargetActorPos::loadParams_();
}

}  // namespace uking::ai
