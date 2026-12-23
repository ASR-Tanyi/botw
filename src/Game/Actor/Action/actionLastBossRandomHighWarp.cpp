#include "Game/Actor/Action/actionLastBossRandomHighWarp.h"

namespace uking::action {

LastBossRandomHighWarp::LastBossRandomHighWarp(const InitArg& arg) : LastBossNormalWarp(arg) {}

LastBossRandomHighWarp::~LastBossRandomHighWarp() = default;

bool LastBossRandomHighWarp::init_(sead::Heap* heap) {
    if (!LastBossNormalWarp::init_(heap))
        return false;

    _11c = 0;
    return true;
}

void LastBossRandomHighWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    LastBossNormalWarp::enter_(params);
}

void LastBossRandomHighWarp::leave_() {
    LastBossNormalWarp::leave_();
}

void LastBossRandomHighWarp::loadParams_() {
    LastBossNormalWarp::loadParams_();
    getStaticParam(&mHighPosWarpRate_s, "HighPosWarpRate");
    getStaticParam(&mRandomRate_s, "RandomRate");
    getStaticParam(&mHighOffsetY_s, "HighOffsetY");
    getStaticParam(&mLifeCondition_s, "LifeCondition");
}

void LastBossRandomHighWarp::calc_() {
    LastBossNormalWarp::calc_();
}

bool LastBossRandomHighWarp::shouldSnapWarpPosToGround() const {
    if (_118)
        return false;
    return *mIsWarpAtGround_s;
}

f32 LastBossRandomHighWarp::getWarpPosHeightOffset() const {
    if (_118)
        return *mHighOffsetY_s;
    return LastBossNormalWarp::getWarpPosHeightOffset();
}

}  // namespace uking::action
