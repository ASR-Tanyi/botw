#include "Game/Actor/Player/Action/actionPlayerKokkoGlide.h"

namespace uking::action {

PlayerKokkoGlide::PlayerKokkoGlide(const InitArg& arg) : PlayerParashawlGlideBase(arg) {}

void PlayerKokkoGlide::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerParashawlGlideBase::enter_(params);
}

void PlayerKokkoGlide::leave_() {
    PlayerParashawlGlideBase::leave_();
}

void PlayerKokkoGlide::loadParams_() {
    PlayerParashawlGlideBase::loadParams_();
    getStaticParam(&mEnergyGlide_s, "EnergyGlide");
    getStaticParam(&mNoEnergyTime_s, "NoEnergyTime");
}

void PlayerKokkoGlide::calc_() {
    PlayerParashawlGlideBase::calc_();
    if (!(getPlayer()->_1844.value <= sead::Mathf::epsilon())) {
        getPlayer()->_1844.update();
        getPlayer()->_cf4.set(0x80);
    } else {
        getPlayer()->decreaseStaminaPerSecondImpl(*mEnergyGlide_s, false);
        getPlayer()->_cf4.reset(0x80);
    }
    if (getPlayer()->_1844.value <= sead::Mathf::epsilon() &&
        getPlayer()->isStaminaExhaustedImpl()) {
        getPlayer()->releaseCarriedObject(false);
        _98 = true;
    }
}

bool PlayerKokkoGlide::isFinished() const {
    if (getPlayer()->isSurfingOnGround())
        return true;
    return _98;
}

}  // namespace uking::action
