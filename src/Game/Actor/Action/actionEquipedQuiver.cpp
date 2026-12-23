#include "Game/Actor/Action/actionEquipedQuiver.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

EquipedQuiver::EquipedQuiver(const InitArg& arg) : EquipedOptionalWeaponAction(arg) {}

EquipedQuiver::~EquipedQuiver() = default;

void EquipedQuiver::enter_(ksys::act::ai::InlineParamPack* params) {
    BindAction::enter_(params);
    playAS("Equiped", false, 0, 0, -1.0f);

    s32 num;
    getArrowNum(&num);
    if (num >= 4)
        mActor->getASList()->callPlayer(0, 0, &ksys::as::ASPlayer::setFrameMaybe, 0.0f);
    else
        mActor->getASList()->callPlayer(0, 0, &ksys::as::ASPlayer::setFrameMaybe, 4 - num);
}

void EquipedQuiver::calc_() {
    EquipedOptionalWeaponAction::calc_();
}

}  // namespace uking::action
