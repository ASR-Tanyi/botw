#include "Game/Actor/Action/actionGanonBeamMove.h"

namespace uking::action {

GanonBeamMove::GanonBeamMove(const InitArg& arg) : BeamMove(arg) {}

GanonBeamMove::~GanonBeamMove() = default;

bool GanonBeamMove::init_(sead::Heap* heap) {
    return BeamMove::init_(heap);
}

void GanonBeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    BeamMove::enter_(params);
}

void GanonBeamMove::leave_() {
    BeamMove::leave_();
}

void GanonBeamMove::loadParams_() {
    BeamMove::loadParams_();
    getMapUnitParam(&mAttackPower_m, "AttackPower");
    getMapUnitParam(&mAttackPowerForPlayer_m, "AttackPowerForPlayer");
    getMapUnitParam(&mPosOffset_m, "PosOffset");
}

void GanonBeamMove::calc_() {
    BeamMove::calc_();
}

bool GanonBeamMove::shouldReflect(act::AttackInfo* info) {
    if (*mIsReflectThrownBullet_a)
        return false;
    return BeamMove::shouldReflect(info);
}

bool GanonBeamMove::shouldDeflect(act::AttackInfo* info) {
    if (*mIsReflectThrownBullet_a)
        return false;
    return BeamMove::shouldDeflect(info);
}

s32 GanonBeamMove::getAttackPower() {
    return *mAttackPower_m;
}

s32 GanonBeamMove::getAttackPowerForPlayer() {
    return *mAttackPowerForPlayer_m;
}

}  // namespace uking::action
