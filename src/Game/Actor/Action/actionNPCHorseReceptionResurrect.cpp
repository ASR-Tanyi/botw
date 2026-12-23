#include "Game/Actor/Action/actionNPCHorseReceptionResurrect.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

NPCHorseReceptionResurrect::NPCHorseReceptionResurrect(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

NPCHorseReceptionResurrect::~NPCHorseReceptionResurrect() = default;

bool NPCHorseReceptionResurrect::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCHorseReceptionResurrect::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsOpened = false;
}

void NPCHorseReceptionResurrect::leave_() {
    ksys::act::ai::Action::leave_();
}

void NPCHorseReceptionResurrect::loadParams_() {}

void NPCHorseReceptionResurrect::calc_() {
    act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey, 0);
    act::reduceAngularVelocityByRatio(mActor, 0);

    if (mIsOpened) {
        auto* gdm = ksys::gdt::Manager::instance();
        bool is_selected = false;
        const bool ok = gdm->getParamBypassPerm().get().getBool(&is_selected, "Horse_IsSelected");
        if (is_selected && ok)
            setFinished();
        if (!ui::isShopHorseScreenOpen())
            setFinished();
    } else {
        ui::openShopHorseReceptionResurrect();
        mIsOpened = true;
    }
}

}  // namespace uking::action
