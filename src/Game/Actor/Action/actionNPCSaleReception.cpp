#include "Game/Actor/Action/actionNPCSaleReception.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actNPC.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCSaleReception::NPCSaleReception(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCSaleReception::~NPCSaleReception() = default;

bool NPCSaleReception::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCSaleReception::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::gdt::setFlag_Shop_IsDecide(false);
    if (ui::isShopSaleOpen()) {
        ui::resumeShopScreen();
        return;
    }

    if (auto* npc = sead::DynamicCast<act::NPC>(mActor)) {
        auto& shop_data = npc->getShopData();
        const bool is_purchase = ksys::gdt::getFlag_Shop_IsSelectPurchase();
        if (is_purchase) {
            _30 = false;
            if (shop_data.giveItem(mActor->getParam()->getRes().mShopData, mActor->getName(),
                                   mTableName_d, false)) {
                _30 = true;
            }
        } else {
            _30 = true;
        }
        mFrameCounter = 0;
        ui::openShopSale(&shop_data, is_purchase);
    }
}

void NPCSaleReception::loadParams_() {
    getDynamicParam(&mTableName_d, "TableName");
}

void NPCSaleReception::calc_() {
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
