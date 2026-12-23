#include "Game/Actor/Action/actionLevelFlyRiseLookingTarget.h"

namespace uking::action {

LevelFlyRiseLookingTarget::LevelFlyRiseLookingTarget(const InitArg& arg) : LevelFlyLook(arg) {}

LevelFlyRiseLookingTarget::~LevelFlyRiseLookingTarget() = default;

bool LevelFlyRiseLookingTarget::init_(sead::Heap* heap) {
    return LevelFlyLook::init_(heap);
}

void LevelFlyRiseLookingTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    LevelFlyLook::enter_(params);
}

void LevelFlyRiseLookingTarget::leave_() {
    LevelFlyLook::leave_();
}

void LevelFlyRiseLookingTarget::loadParams_() {
    LevelFlyLook::loadParams_();
}

void LevelFlyRiseLookingTarget::calc_() {
    LevelFlyLook::calc_();
}

bool LevelFlyRiseLookingTarget::isTargetHeightReached(f32 height) const {
    return getTargetHeight() - height <= 0;
}

}  // namespace uking::action
