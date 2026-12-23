#include "Game/Actor/Action/actionNPCSalePictureReception.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actNPC.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCSalePictureReception::NPCSalePictureReception(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCSalePictureReception::~NPCSalePictureReception() = default;

bool NPCSalePictureReception::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCSalePictureReception::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::gdt::setFlag_Shop_IsDecide(false);
    if (ui::isShopSaleOpen()) {
        ui::resumeShopScreen();
        return;
    }

    _30 = false;
    if (auto* npc = sead::DynamicCast<act::NPC>(mActor)) {
        auto& shop_data = npc->getShopData();
        if (shop_data.giveItem(mActor->getParam()->getRes().mShopData, mActor->getName(),
                               mTableName_d, false)) {
            _30 = true;
        }
        mFrameCounter = 0;
        ui::openShopSalePicture(&shop_data);
    }
}

void NPCSalePictureReception::leave_() {
    ksys::act::ai::Action::leave_();
}

void NPCSalePictureReception::loadParams_() {
    getDynamicParam(&mTableName_d, "TableName");
}

void NPCSalePictureReception::calc_() {
    act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey, 0);
    act::reduceAngularVelocityByRatio(mActor, 0);

    if (_30) {
        if (mFrameCounter >= 2) {
            if (ksys::gdt::getFlag_Shop_DecideTrig()) {
                ksys::gdt::setFlag_Shop_IsDecide(true);
                ksys::gdt::setFlag_Shop_CurrentItemState(ksys::gdt::getFlag_Shop_ItemState());
                const char* item_name;
                ksys::gdt::getFlag_Shop_SelectItemName(&item_name);
                ksys::gdt::setFlag_Shop_SelectItemNameJpn(item_name);
                ksys::gdt::setFlag_Shop_DecideTrig(false);
                setFinished();
            }
            if (!ui::isShopSaleOpen()) {
                if (auto* npc = sead::DynamicCast<act::NPC>(mActor))
                    npc->getShopData().saveStockToGameData(mActor->getName());
                setFinished();
            }
        } else {
            ++mFrameCounter;
        }
    } else {
        setFailed();
    }
}

}  // namespace uking::action
