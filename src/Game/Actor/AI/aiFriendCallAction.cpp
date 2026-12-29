#include "Game/Actor/AI/aiFriendCallAction.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

FriendCallAction::FriendCallAction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool FriendCallAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void FriendCallAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void FriendCallAction::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool FriendCallAction::handleAck_(const ksys::MessageAck* message) {
    return _60.handleAck(*message);
}

void FriendCallAction::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mNearDistH_s, "NearDistH");
    getStaticParam(&mNearDistVMax_s, "NearDistVMax");
    getStaticParam(&mNearDistVMin_s, "NearDistVMin");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool FriendCallAction::handleMessage_(const ksys::Message* message) {
    _90.receive(*message);
    if (*mTargetActor_d == _90.getSender())
        return true;
    _90.reset();
    return false;
}

}  // namespace uking::ai
