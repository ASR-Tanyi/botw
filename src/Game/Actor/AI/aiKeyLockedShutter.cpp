#include "Game/Actor/AI/aiKeyLockedShutter.h"
#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

KeyLockedShutter::KeyLockedShutter(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void KeyLockedShutter::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void KeyLockedShutter::loadParams_() {}

bool KeyLockedShutter::handleMessage_(const ksys::Message* message) {
    if (isCurrentChild("クローズ待機") &&
        ksys::gdt::getSmallKeyNum(StageInfo::getCurrentMapName()) > 0 && _38.receive(*message)) {
        return true;
    }
    return false;
}

}  // namespace uking::ai
