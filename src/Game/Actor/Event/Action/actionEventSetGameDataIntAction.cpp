#include "Game/Actor/Event/Action/actionEventSetGameDataIntAction.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

EventSetGameDataIntAction::EventSetGameDataIntAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EventSetGameDataIntAction::~EventSetGameDataIntAction() = default;

bool EventSetGameDataIntAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool EventSetGameDataIntAction::oneShot_() {
    if (auto* gdm = ksys::gdt::Manager::instance())
        return gdm->setS32NoCheck(*mValue_d, mGameDataIntName_d);
    return false;
}

void EventSetGameDataIntAction::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mGameDataIntName_d, "GameDataIntName");
}

}  // namespace uking::action
