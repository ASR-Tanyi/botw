#include "Game/Actor/Behavior/behaviorBeastGanonLastBlowOffMes.h"

namespace uking::behavior {

BeastGanonLastBlowOffMes::BeastGanonLastBlowOffMes(const InitArg& arg)
    : SimpleAtvUnitOpenDlgRnd3(arg) {}

BeastGanonLastBlowOffMes::~BeastGanonLastBlowOffMes() = default;

// FIXME: implement
bool BeastGanonLastBlowOffMes::init_(sead::Heap* heap) {
    return true;
}

void BeastGanonLastBlowOffMes::enter() {
    SimpleAtvUnitOpenDlgRnd3::enter();
}

// FIXME: implement
void BeastGanonLastBlowOffMes::calc() {}

void BeastGanonLastBlowOffMes::leave() {
    SimpleAtvUnitOpenDlgRnd3::leave();
}

void BeastGanonLastBlowOffMes::loadParams() {
    SimpleAtvUnitOpenDlgRnd3::loadParams();
    getStaticParam(&mDistXZ_s, "DistXZ");
    getStaticParam(&mSubsY_s, "SubsY");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getStaticParam(&mXZBaseNode_s, "XZBaseNode");
}

// FIXME: implement
bool BeastGanonLastBlowOffMes::shouldSuppressDialog() {
    return false;
}

}  // namespace uking::behavior
