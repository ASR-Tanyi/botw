#include "Game/Actor/Player/Action/actionPlayerStainCarryWait.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

PlayerStainCarryWait::PlayerStainCarryWait(const InitArg& arg) : PlayerAction(arg) {}

void PlayerStainCarryWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(1);
    if (getPlayer()->getASList()->getCurrentASName(0, 0) != "DemoWait")
        getPlayer()->switchToAnimSequenceMaybe("DemoWait", true, -1.0f);
    mReceivedMessage = false;
}

void PlayerStainCarryWait::leave_() {
    if (auto* mgr = ui::PauseMenuDataMgr::instance())
        mgr->removeGrabbedItems();
}

bool PlayerStainCarryWait::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x8000003)) {
        mReceivedMessage = true;
        return true;
    }
    return false;
}

void PlayerStainCarryWait::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
