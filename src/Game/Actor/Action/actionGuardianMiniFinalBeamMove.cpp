#include "Game/Actor/Action/actionGuardianMiniFinalBeamMove.h"

namespace uking::action {

GuardianMiniFinalBeamMove::GuardianMiniFinalBeamMove(const InitArg& arg) : GuardianBeamFire(arg) {}

GuardianMiniFinalBeamMove::~GuardianMiniFinalBeamMove() = default;

void GuardianMiniFinalBeamMove::enter_(ksys::act::ai::InlineParamPack* params) {
    GuardianBeamFire::enter_(params);
    _80 = false;
}

void GuardianMiniFinalBeamMove::leave_() {
    notifyAttackerOnPlayerContact();
    GuardianBeamFire::leave_();
}

void GuardianMiniFinalBeamMove::loadParams_() {
    GuardianBeamFire::loadParams_();
}

bool GuardianMiniFinalBeamMove::isFinished() const {
    return mFlags.isOn(Flag::Finished);
}

void GuardianMiniFinalBeamMove::calc_() {
    GuardianBeamFire::calc_();
    notifyAttackerOnPlayerContact();
}

}  // namespace uking::action
