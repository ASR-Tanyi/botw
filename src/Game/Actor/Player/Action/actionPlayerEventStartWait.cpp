#include "Game/Actor/Player/Action/actionPlayerEventStartWait.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerEventStartWait::PlayerEventStartWait(const InitArg& arg) : PlayerAction(arg) {}

PlayerEventStartWait::~PlayerEventStartWait() = default;

void PlayerEventStartWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerEventStartWait::leave_() {
    if (getPlayer()->isSquatting()) {
        const auto* event = ksys::evt::Manager::instance()->getActiveEvent();
        if (!event || !event->hasFlag(ksys::evt::Event::Flag::EnableSquat)) {
            if (auto* controller = getPlayer()->getCharacterController())
                controller->changeFormMaybe(getPlayer()->_1cd4);
            getPlayer()->getAwarenessSourceHolder()->getSource()->setFlag(0, false);
        }
    }
    ksys::evt::Manager::instance()->getFlags1d2f4().reset(1);
}

void PlayerEventStartWait::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
