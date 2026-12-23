#include "Game/Actor/Action/actionNPCSaleCollectedItem.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actNPC.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCSaleCollectedItem::NPCSaleCollectedItem(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCSaleCollectedItem::~NPCSaleCollectedItem() = default;

bool NPCSaleCollectedItem::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NPCSaleCollectedItem::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::gdt::setFlag_Shop_IsDecide(false);
    if (ui::isShopSaleCollectedItemOpen()) {
        ui::resumeShopScreen();
        return;
    }

    mFrameCounter = 0;
    _30 = false;
    if (auto* npc = sead::DynamicCast<act::NPC>(mActor)) {
        auto& shop_data = npc->getShopData();
        if (shop_data.giveItem(mActor->getParam()->getRes().mShopData, mActor->getName(),
                               mTableName_d, true)) {
            _30 = true;
        }
        ui::openShopSaleCollectedItem(&shop_data);
    }
}

void NPCSaleCollectedItem::leave_() {
    ksys::act::ai::Action::leave_();
}

void NPCSaleCollectedItem::loadParams_() {
    getDynamicParam(&mTableName_d, "TableName");
}

void NPCSaleCollectedItem::calc_() {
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
            if (!ui::isShopSaleCollectedItemOpen()) {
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
