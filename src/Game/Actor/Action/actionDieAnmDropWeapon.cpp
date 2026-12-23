#include "Game/Actor/Action/actionDieAnmDropWeapon.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

DieAnmDropWeapon::DieAnmDropWeapon(const InitArg& arg) : DieAnm(arg) {}

DieAnmDropWeapon::~DieAnmDropWeapon() = default;

void DieAnmDropWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    DieAnm::enter_(params);
    sead::Vector3f velocity;
    velocity.e = sead::Vector3f::ey.e;
    velocity *= *mWeaponDropSpeedY_s;
    ai::dropAllWeapons(mActor, velocity, true, false, nullptr, false);
}

void DieAnmDropWeapon::loadParams_() {
    DieAnm::loadParams_();
    getStaticParam(&mWeaponDropSpeedY_s, "WeaponDropSpeedY");
}

}  // namespace uking::action
