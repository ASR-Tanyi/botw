#include "Game/Actor/Action/actionForkASTrgDeleteEquip.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actWeapon.h"

namespace uking::action {

ForkASTrgDeleteEquip::ForkASTrgDeleteEquip(const InitArg& arg) : ForkASTrgDelete(arg) {}

ForkASTrgDeleteEquip::~ForkASTrgDeleteEquip() = default;

void ForkASTrgDeleteEquip::deleteTarget() {
    if (auto* weapon = ai::getEquippedWeaponChecked(mActor, *mWeaponIdx_s))
        weapon->deleteLater(ksys::act::BaseProc::DeleteReason::_0);
}

void ForkASTrgDeleteEquip::loadParams_() {
    ForkASTrgDelete::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

}  // namespace uking::action
