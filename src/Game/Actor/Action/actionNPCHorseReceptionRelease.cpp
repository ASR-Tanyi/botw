#include "Game/Actor/Action/actionNPCHorseReceptionRelease.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

NPCHorseReceptionRelease::NPCHorseReceptionRelease(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

NPCHorseReceptionRelease::~NPCHorseReceptionRelease() = default;

void NPCHorseReceptionRelease::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsOpened = false;
}

void NPCHorseReceptionRelease::calc_() {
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
        ui::openShopHorseReceptionRelease();
        mIsOpened = true;
    }
}

}  // namespace uking::action
