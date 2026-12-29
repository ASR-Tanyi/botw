#include "Game/Actor/Action/actionDynamicFireWood.h"
#include "Game/Actor/actDieInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

DynamicFireWood::DynamicFireWood(const InitArg& arg) : FireWood(arg) {}

DynamicFireWood::~DynamicFireWood() = default;

bool DynamicFireWood::init_(sead::Heap* heap) {
    return FireWood::init_(heap);
}

void DynamicFireWood::enter_(ksys::act::ai::InlineParamPack* params) {
    FireWood::enter_(params);
    mIsDeleteRequested = false;
}

void DynamicFireWood::leave_() {
    FireWood::leave_();
}

void DynamicFireWood::loadParams_() {
    FireWood::loadParams_();
}

void DynamicFireWood::calc_() {
    FireWood::calc_();
    if (mIsDeleteRequested) {
        if (auto* die_info = mActor->getDieInfo())
            die_info->mType = act::DieInfo::Type(1);
        mActor->killWithDropsAndEffects(0);
    }
}

bool DynamicFireWood::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x80000be) && !mIsDemoCalled) {
        mIsDeleteRequested = true;
        return true;
    }
    return FireWood::handleMessage_(message);
}

bool DynamicFireWood::canTriggerDemo() {
    if (mIsDeleteRequested)
        return false;
    return FireWood::canTriggerDemo();
}

}  // namespace uking::action
