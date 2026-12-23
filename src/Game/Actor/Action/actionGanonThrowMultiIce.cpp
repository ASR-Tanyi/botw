#include "Game/Actor/Action/actionGanonThrowMultiIce.h"

namespace uking::action {

GanonThrowMultiIce::GanonThrowMultiIce(const InitArg& arg) : GanonThrowFireBall(arg) {}

GanonThrowMultiIce::~GanonThrowMultiIce() = default;

bool GanonThrowMultiIce::init_(sead::Heap* heap) {
    return GanonThrowFireBall::init_(heap);
}

void GanonThrowMultiIce::enter_(ksys::act::ai::InlineParamPack* params) {
    GanonThrowFireBall::enter_(params);
    _158 = 1;
    _15c = 0;
    _160 = true;
}

void GanonThrowMultiIce::leave_() {
    GanonThrowFireBall::leave_();
}

void GanonThrowMultiIce::loadParams_() {
    GanonThrowFireBall::loadParams_();
    getStaticParam(&mThrowNumAtSameTiming_s, "ThrowNumAtSameTiming");
    getDynamicParam(&mThrowPartsName1_d, "ThrowPartsName1");
    getDynamicParam(&mThrowPartsName2_d, "ThrowPartsName2");
    getDynamicParam(&mThrowPartsName3_d, "ThrowPartsName3");
    getDynamicParam(&mThrowPartsName4_d, "ThrowPartsName4");
    getDynamicParam(&mThrowPartsName5_d, "ThrowPartsName5");
    getDynamicParam(&mThrowPartsName6_d, "ThrowPartsName6");
    getDynamicParam(&mThrowPartsName7_d, "ThrowPartsName7");
    getDynamicParam(&mThrowPartsName8_d, "ThrowPartsName8");
}

void GanonThrowMultiIce::calc_() {
    GanonThrowFireBall::calc_();
}

const sead::SafeString& GanonThrowMultiIce::getBallActorName(s32 idx) const {
    switch (idx) {
    case 0:
        return GanonThrowFireBall::getBallActorName(0);
    case 1:
        return mThrowPartsName1_d;
    case 2:
        return mThrowPartsName2_d;
    case 3:
        return mThrowPartsName3_d;
    case 4:
        return mThrowPartsName4_d;
    case 5:
        return mThrowPartsName5_d;
    case 6:
        return mThrowPartsName6_d;
    case 7:
        return mThrowPartsName7_d;
    case 8:
        return mThrowPartsName8_d;
    default:
        return GanonThrowFireBall::getBallActorName(0);
    }
}

void GanonThrowMultiIce::getBallSpawnOffset(sead::Vector3f* offset, s32 idx) const {
    GanonThrowFireBall::getBallSpawnOffset(offset, 0);
}

}  // namespace uking::action
