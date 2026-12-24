#include "Game/Actor/Action/actionSetActorNameToGameDataString.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

SetActorNameToGameDataString::SetActorNameToGameDataString(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SetActorNameToGameDataString::~SetActorNameToGameDataString() = default;

bool SetActorNameToGameDataString::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SetActorNameToGameDataString::loadParams_() {
    getDynamicParam(&mGameDataStringName_d, "GameDataStringName");
    getDynamicParam(&mActorName_d, "ActorName");
}

// NON_MATCHING: the game data manager instance is loaded before the parameters
bool SetActorNameToGameDataString::oneShot_() {
    auto* gdm = ksys::gdt::Manager::instance();
    const auto& flag_name = mGameDataStringName_d;
    return gdm->setStr(mActorName_d.cstr(), flag_name);
}

}  // namespace uking::action
