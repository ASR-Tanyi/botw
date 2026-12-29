#include "Game/Actor/AI/aiStoneStickRoot.h"
#include "Game/GearMgr.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

StoneStickRoot::StoneStickRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

StoneStickRoot::~StoneStickRoot() = default;

bool StoneStickRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void StoneStickRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void StoneStickRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void StoneStickRoot::loadParams_() {
    getStaticParam(&mFixPoint_s, "FixPoint");
}

bool StoneStickRoot::handleMessage_(const ksys::Message* message) {
    if (!message || !_48)
        return false;
    auto* gear_mgr = GearMgr::instance();
    if (!gear_mgr)
        return false;

    if (message->getType() == ksys::MessageType(0x3000003)) {
        gear_mgr->setStopped(true);
    } else if (message->getType() == ksys::MessageType(0x3000004)) {
        gear_mgr->setStopped(false);
        return true;
    }
    return false;
}

}  // namespace uking::ai
