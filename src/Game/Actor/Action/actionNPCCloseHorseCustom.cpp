#include "Game/Actor/Action/actionNPCCloseHorseCustom.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

NPCCloseHorseCustom::NPCCloseHorseCustom(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCCloseHorseCustom::~NPCCloseHorseCustom() = default;

bool NPCCloseHorseCustom::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCCloseHorseCustom::enter_(ksys::act::ai::InlineParamPack* params) {
    ui::closeHorseCustomShop();
}

void NPCCloseHorseCustom::leave_() {
    ksys::act::ai::Action::leave_();
}

void NPCCloseHorseCustom::loadParams_() {}

void NPCCloseHorseCustom::calc_() {
    act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey, 0);
    act::reduceAngularVelocityByRatio(mActor, 0);
    if (!ui::isHorseCustomShopOpen())
        setFinished();
}

}  // namespace uking::action
