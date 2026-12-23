#include "Game/Actor/Action/actionNPCDyeShopSelectMaterial.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCDyeShopSelectMaterial::NPCDyeShopSelectMaterial(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

NPCDyeShopSelectMaterial::~NPCDyeShopSelectMaterial() = default;

bool NPCDyeShopSelectMaterial::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCDyeShopSelectMaterial::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::gdt::setFlag_Shop_IsDecide(false);
    if (ui::isDyeShopSelectMaterialOpen()) {
        ui::resumeDyeShopSelectMaterialMaybe();
    } else {
        mFrameCounter = 0;
        ui::openDyeShopSelectMaterial();
    }
}

void NPCDyeShopSelectMaterial::leave_() {
    ksys::act::ai::Action::leave_();
}

void NPCDyeShopSelectMaterial::loadParams_() {}

void NPCDyeShopSelectMaterial::calc_() {
    act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey, 0);
    act::reduceAngularVelocityByRatio(mActor, 0);

    if (mFrameCounter >= 2) {
        const bool has_no_item = ksys::gdt::getFlag_Shop_ItemState() == 0;
        const bool is_decided = ksys::gdt::getFlag_Shop_DecideTrig();
        const bool is_open = ui::isDyeShopSelectMaterialOpen();
        if ((is_decided && has_no_item) || !is_open) {
            if (is_decided) {
                ksys::gdt::setFlag_Shop_IsDecide(true);
                ksys::gdt::setFlag_Shop_DecideTrig(false);
            }
            setFinished();
        }
    } else {
        ++mFrameCounter;
    }
}

}  // namespace uking::action
