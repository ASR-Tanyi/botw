#include "Game/Actor/Player/Action/actionPlayerHellStartWait.h"
#include <thread/seadCriticalSection.h>
#include "KingSystem/Event/evtManager.h"

namespace uking::action {

PlayerHellStartWait::PlayerHellStartWait(const InitArg& arg) : PlayerAction(arg) {}

PlayerHellStartWait::~PlayerHellStartWait() = default;

void PlayerHellStartWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerHellStartWait::leave_() {
    ksys::evt::Manager::instance()->getFlags1d2f4().reset(1);
}

void PlayerHellStartWait::calc_() {
    auto* player = getPlayer();
    {
        sead::ScopedLock<sead::CriticalSection> lock(&player->_ca0);
        player->_ce0.set(8);
    }
    getPlayer()->actionCommon();
    event::callPlayerRespawnEvent(getPlayer());
    getPlayer()->_c4c.set(0x10);
}

}  // namespace uking::action
