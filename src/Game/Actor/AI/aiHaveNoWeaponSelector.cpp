#include "Game/Actor/AI/aiHaveNoWeaponSelector.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::ai {

HaveNoWeaponSelector::HaveNoWeaponSelector(const InitArg& arg) : EquipHaveSelector(arg) {}

HaveNoWeaponSelector::~HaveNoWeaponSelector() = default;

bool HaveNoWeaponSelector::hasNoEquipment() {
    return isUnarmed(mActor);
}

}  // namespace uking::ai
