#include "Game/Actor/Action/actionEventUpdateMiniGameBestScore.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

EventUpdateMiniGameBestScore::EventUpdateMiniGameBestScore(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EventUpdateMiniGameBestScore::~EventUpdateMiniGameBestScore() = default;

bool EventUpdateMiniGameBestScore::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventUpdateMiniGameBestScore::loadParams_() {
    getDynamicParam(&mType_d, "Type");
}

bool EventUpdateMiniGameBestScore::oneShot_() {
    if (*mType_d == 0) {
        const s32 score = ksys::gdt::getFlag_CurrentTotalGetRupeeInMiniGame(false);
        if (score > ksys::gdt::getFlag_GoronCamp_BestScore(false))
            ksys::gdt::setFlag_GoronCamp_BestScore(score, false);
    }
    return true;
}

}  // namespace uking::action
