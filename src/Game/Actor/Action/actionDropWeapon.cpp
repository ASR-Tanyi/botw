#include "Game/Actor/Action/actionDropWeapon.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

DropWeapon::DropWeapon(const InitArg& arg) : OnetimeStopASPlay(arg) {}

DropWeapon::~DropWeapon() = default;

bool DropWeapon::init_(sead::Heap* heap) {
    return OnetimeStopASPlay::init_(heap);
}

void DropWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    OnetimeStopASPlay::enter_(params);
}

void DropWeapon::leave_() {
    OnetimeStopASPlay::leave_();
}

void DropWeapon::loadParams_() {
    OnetimeStopASPlay::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mWeaponDropSpeedXZ_s, "WeaponDropSpeedXZ");
    getStaticParam(&mWeaponDropSpeedY_s, "WeaponDropSpeedY");
    getStaticParam(&mAngleOffsetY_s, "AngleOffsetY");
    getStaticParam(&mChemReset_s, "ChemReset");
}

void DropWeapon::calc_() {
    OnetimeStopASPlay::calc_();
    if (ai::checkASTriggerEvent(mActor, 0x46, nullptr, 0, 0))
        dropWeaponWithVelocity();
}

}  // namespace uking::action
