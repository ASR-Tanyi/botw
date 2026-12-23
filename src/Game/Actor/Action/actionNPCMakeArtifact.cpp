#include "Game/Actor/Action/actionNPCMakeArtifact.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCMakeArtifact::NPCMakeArtifact(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCMakeArtifact::~NPCMakeArtifact() {
    mShopData.freeItemBuffer();
}

bool NPCMakeArtifact::init_(sead::Heap* heap) {
    mShopData.initFromBshopMaybe(mActor->getParam()->getRes().mShopData, heap);
    return true;
}

void NPCMakeArtifact::enter_(ksys::act::ai::InlineParamPack* params) {
    mHasShopData =
        mShopData.loadMakeItemNamesFromShopTable(mActor->getParam()->getRes().mShopData, "Ancient");
    mIsOpened = false;
    ksys::gdt::setFlag_Shop_IsDecide(false);
}

void NPCMakeArtifact::leave_() {
    ksys::act::ai::Action::leave_();
}

void NPCMakeArtifact::loadParams_() {}

void NPCMakeArtifact::calc_() {
    act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey, 0);
    act::reduceAngularVelocityByRatio(mActor, 0);

    if (!mHasShopData) {
        setFailed();
        return;
    }

    if (mIsOpened) {
        if (ui::isShopMakeArtifactOpen()) {
            if (!ksys::gdt::getFlag_Shop_DecideTrig())
                return;
            ksys::gdt::setFlag_Shop_IsDecide(true);
            ksys::gdt::setFlag_Shop_CurrentItemState(ksys::gdt::getFlag_Shop_ItemState());
            const char* item_name;
            ksys::gdt::getFlag_Shop_SelectItemName(&item_name);
            ksys::gdt::setFlag_PlacedItemName(item_name);
            ksys::gdt::setFlag_Shop_SelectItemNameJpn(item_name);
            ksys::gdt::setFlag_Shop_DecideTrig(false);
        }
        setFinished();
    } else {
        if (ui::isShopMakeArtifactOpen())
            ui::resumeShopScreen();
        else
            ui::openShopMakeArtifact(&mShopData);
        mIsOpened = true;
    }
}

}  // namespace uking::action
