#include "Game/Actor/Action/actionAreaBase.h"
#include "Game/Actor/actAreaActor.h"

namespace uking::action {

AreaBase::AreaBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void AreaBase::loadParams_() {
    getMapUnitParam(&mEnableCharacterOn_m, "EnableCharacterOn");
}

void AreaBase::calc_() {
    auto* area = sead::DynamicCast<act::AreaActor>(mActor);
    if (!area)
        return;

    if (area->isCharacterStandingOnEnabled() != *mEnableCharacterOn_m)
        area->setCharacterStandingOnEnabled(*mEnableCharacterOn_m);
}

}  // namespace uking::action
