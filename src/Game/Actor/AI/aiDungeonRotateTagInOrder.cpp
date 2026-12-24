#include "Game/Actor/AI/aiDungeonRotateTagInOrder.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

DungeonRotateTagInOrder::DungeonRotateTagInOrder(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool DungeonRotateTagInOrder::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DungeonRotateTagInOrder::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsSignalOn = false;
    if (mActor->checkBasicSig())
        changeChild("回転");
    else
        changeChild("待機");
}

void DungeonRotateTagInOrder::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DungeonRotateTagInOrder::calc_() {
    auto* actor = mActor;
    bool should_wait;
    if (mIsSignalOn == actor->checkBasicSig()) {
        should_wait = true;
    } else {
        mIsSignalOn = actor->checkBasicSig();
        should_wait = *mRotateTurnOn_s && !actor->checkBasicSig();
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("回転"))
            changeChild("待機");
    } else if (child->isChangeable()) {
        if (isCurrentChild("待機") && !should_wait)
            changeChild("回転");
    }
}

void DungeonRotateTagInOrder::loadParams_() {
    getStaticParam(&mRotateTurnOn_s, "RotateTurnOn");
}

}  // namespace uking::ai
