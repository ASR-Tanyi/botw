#include "Game/Actor/AI/aiWindGenerator.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

WindGenerator::WindGenerator(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool WindGenerator::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WindGenerator::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    const bool is_active = !actor->hasPlacementLinkForBasicSig() || actor->checkBasicSig();
    if (is_active)
        changeToWindControl();
    else
        changeToWait();
}

void WindGenerator::calc_() {
    auto* actor = mActor;
    auto* child = getCurrentChild();
    if (!actor->hasPlacementLinkForBasicSig())
        return;

    if (isCurrentChild("待機") && child->isChangeable() && actor->checkBasicSig())
        changeToWindControl();
    else if (isCurrentChild("風制御") && child->isFinished())
        changeToWait();
}

void WindGenerator::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WindGenerator::changeToWait() {
    changeChild("待機");
}

void WindGenerator::changeToWindControl() {
    ksys::act::ai::InlineParamPack params;
    changeChild("風制御");
}

void WindGenerator::loadParams_() {}

bool WindGenerator::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x3000003)) {
        if (isCurrentChild("待機"))
            return false;
        changeToWait();
        return true;
    }
    if (message->getType() == ksys::MessageType(0x3000004)) {
        if (mActor->hasPlacementLinkForBasicSig())
            return false;
        if (!isCurrentChild("待機"))
            return false;
        changeToWindControl();
        return true;
    }
    return false;
}

}  // namespace uking::ai
