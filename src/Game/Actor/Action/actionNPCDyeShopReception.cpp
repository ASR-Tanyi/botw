#include "Game/Actor/Action/actionNPCDyeShopReception.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCDyeShopReception::NPCDyeShopReception(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCDyeShopReception::~NPCDyeShopReception() = default;

bool NPCDyeShopReception::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCDyeShopReception::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void NPCDyeShopReception::calc_() {
    act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey, 0);
    act::reduceAngularVelocityByRatio(mActor, 0);

    if (mIsOpened) {
        if (mFrameCounter >= 2) {
            if (ksys::gdt::getFlag_Shop_DecideTrig()) {
                ksys::gdt::setFlag_Shop_IsDecide(true);
                ksys::gdt::setFlag_Shop_DecideTrig(false);
            }
            if (!ui::isDyeShopOpen())
                setFinished();
        } else {
            ++mFrameCounter;
        }
    } else {
        setFailed();
    }
}

}  // namespace uking::action
