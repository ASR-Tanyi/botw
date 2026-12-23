#include "Game/Actor/Action/actionNPCHorseReception.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

NPCHorseReception::NPCHorseReception(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCHorseReception::~NPCHorseReception() = default;

void NPCHorseReception::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsOpened = false;
}

void NPCHorseReception::calc_() {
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
        ui::openShopHorseReception();
        mIsOpened = true;
    }
}

}  // namespace uking::action
