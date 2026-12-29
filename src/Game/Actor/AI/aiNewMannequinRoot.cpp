#include "Game/Actor/AI/aiNewMannequinRoot.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

NewMannequinRoot::NewMannequinRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NewMannequinRoot::~NewMannequinRoot() = default;

bool NewMannequinRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NewMannequinRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    mAttentionBinder.selectActionCodeFromClients(actor);
    const bool is_used = actor->isWaitRevivalForUsed();
    actor = mActor;
    if (is_used) {
        ksys::act::disableAllAttClients(actor);
        mAttentionBinder.reset();
        changeChild("装備なし");
    } else {
        actor->emitBasicSigOff();
        ksys::act::enableAllAttClients(actor);
        mAttentionBinder.reset();
        changeChild("装備あり");
    }
}

void NewMannequinRoot::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        return;
    child->isChangeable();
}

bool NewMannequinRoot::handleMessage_(const ksys::Message* message) {
    if (isCurrentChild("装備あり"))
        return handleGetItemMessage(message, &mAttentionBinder, mActor, nullptr);
    return false;
}

void NewMannequinRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void NewMannequinRoot::loadParams_() {
    getMapUnitParam(&mArmorDyeColor_m, "ArmorDyeColor");
    getMapUnitParam(&mShopSellType_m, "ShopSellType");
}

}  // namespace uking::ai
