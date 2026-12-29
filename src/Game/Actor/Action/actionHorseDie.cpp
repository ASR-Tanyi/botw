#include "Game/Actor/Action/actionHorseDie.h"
#include "Game/Actor/actDieInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

HorseDie::HorseDie(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool HorseDie::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void HorseDie::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void HorseDie::leave_() {
    ksys::act::ai::Action::leave_();
}

void HorseDie::loadParams_() {
    getStaticParam(&mDyingFrames_s, "DyingFrames");
    getStaticParam(&mCheckIfStable_s, "CheckIfStable");
    getStaticParam(&mASName_s, "ASName");
}

void HorseDie::calc_() {
    ksys::act::ai::Action::calc_();
}

bool HorseDie::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x380001c)) {
        auto* die_info = mActor->getDieInfo();
        const bool delete_directly = die_info ? die_info->_0 : true;
        if (!delete_directly) {
            mActor->deleteAndEmit(0);
        } else {
            mActor->deleteEx(ksys::act::Actor::DeleteType::_4,
                             ksys::act::BaseProc::DeleteReason::_0);
        }
        return true;
    }
    return false;
}

}  // namespace uking::action
