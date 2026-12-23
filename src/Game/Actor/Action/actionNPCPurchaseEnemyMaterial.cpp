#include "Game/Actor/Action/actionNPCPurchaseEnemyMaterial.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCPurchaseEnemyMaterial::NPCPurchaseEnemyMaterial(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

NPCPurchaseEnemyMaterial::~NPCPurchaseEnemyMaterial() = default;

bool NPCPurchaseEnemyMaterial::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCPurchaseEnemyMaterial::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::gdt::setFlag_Shop_IsDecide(false);
    if (ui::isShopPurchaseEnemyMaterialOpen()) {
        ui::resumeShopScreen();
    } else {
        mFrameCounter = 0;
        ui::openShopPurchaseEnemyMaterial();
    }
}

void NPCPurchaseEnemyMaterial::calc_() {
    act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey, 0);
    act::reduceAngularVelocityByRatio(mActor, 0);

    if (mFrameCounter >= 2) {
        if (ksys::gdt::getFlag_Shop_DecideTrig()) {
            ksys::gdt::setFlag_Shop_IsDecide(true);
            ksys::gdt::setFlag_Shop_CurrentItemState(ksys::gdt::getFlag_Shop_ItemState());
            const char* item_name;
            ksys::gdt::getFlag_Shop_SelectItemName(&item_name);
            ksys::gdt::setFlag_Shop_SelectItemNameJpn(item_name);
            ksys::gdt::setFlag_Shop_DecideTrig(false);
            setFinished();
        } else if (!ui::isShopPurchaseEnemyMaterialOpen()) {
            setFinished();
        }
    } else {
        ++mFrameCounter;
    }
}

}  // namespace uking::action
