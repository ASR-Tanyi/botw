#include "Game/Actor/Action/actionSetEnterDungeonFlag.h"
#include "Game/Scene/gameStageInfo.h"
#include "Game/gamePlayReport.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"

namespace uking::action {

SetEnterDungeonFlag::SetEnterDungeonFlag(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetEnterDungeonFlag::~SetEnterDungeonFlag() = default;

bool SetEnterDungeonFlag::oneShot_() {
    ksys::gdt::setDungeonEntered(StageInfo::getCurrentMapName(), true);
    reportDungeon(StageInfo::getCurrentMapName(), "first");
    return true;
}

bool SetEnterDungeonFlag::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SetEnterDungeonFlag::loadParams_() {}

}  // namespace uking::action
