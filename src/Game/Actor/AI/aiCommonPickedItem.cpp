#include "Game/Actor/AI/aiCommonPickedItem.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

const sead::SafeString& CommonPickedItem::getAttClientNameMaybe() {
    return mGetAttKeyName_s;
}

CommonPickedItem::CommonPickedItem(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

CommonPickedItem::~CommonPickedItem() = default;

bool CommonPickedItem::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void CommonPickedItem::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void CommonPickedItem::leave_() {
    ksys::act::disableAllAttClients(mActor);
}

void CommonPickedItem::loadParams_() {
    getStaticParam(&mCanGetOnBurning_s, "CanGetOnBurning");
    getStaticParam(&mIsControlNoticeDo_s, "IsControlNoticeDo");
    getStaticParam(&mGetAttKeyName_s, "GetAttKeyName");
    getMapUnitParam(&mIsPlayerPut_m, "IsPlayerPut");
    getMapUnitParam(&mDropTable_m, "DropTable");
    getMapUnitParam(&mDropActor_m, "DropActor");
    getAITreeVariable(&mGetNumLeft_a, "GetNumLeft");
}

void CommonPickedItem::disableAllAttClients() {
    ksys::act::disableAllAttClients(mActor);
}

}  // namespace uking::ai
