#include "Game/Actor/AI/aiSandwormReaction.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSensorUtil.h"

namespace uking::ai {

SandwormReaction::SandwormReaction(const InitArg& arg) : EnemyDefaultReaction(arg) {}

SandwormReaction::~SandwormReaction() = default;

bool SandwormReaction::init_(sead::Heap* heap) {
    return EnemyDefaultReaction::init_(heap);
}

void SandwormReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyDefaultReaction::enter_(params);
    act::restoreTgtBodyContactLayer(mActor);
}

void SandwormReaction::leave_() {
    EnemyDefaultReaction::leave_();
    act::setTgtBodyContactLayerSensorQueryOnly(mActor);
}

void SandwormReaction::calc_() {
    EnemyDefaultReaction::calc_();
}

void SandwormReaction::loadParams_() {
    EnemyDefaultReaction::loadParams_();
}

}  // namespace uking::ai
