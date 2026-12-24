#include "Game/Actor/Event/Action/actionEventResetQuestAction.h"
#include "KingSystem/Quest/qstManager.h"

namespace uking::action {

EventResetQuestAction::EventResetQuestAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventResetQuestAction::~EventResetQuestAction() = default;

bool EventResetQuestAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool EventResetQuestAction::oneShot_() {
    auto* quest_mgr = ksys::qst::Manager::instance();
    if (!quest_mgr)
        return false;
    quest_mgr->resetQuest(mQuestName_d);
    return true;
}

void EventResetQuestAction::loadParams_() {
    getDynamicParam(&mQuestName_d, "QuestName");
}

}  // namespace uking::action
