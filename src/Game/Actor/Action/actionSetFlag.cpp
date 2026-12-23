#include "Game/Actor/Action/actionSetFlag.h"
#include <prim/seadSafeString.h>
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

SetFlag::SetFlag(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetFlag::~SetFlag() = default;

bool SetFlag::oneShot_() {
    auto* gdm = ksys::gdt::Manager::instance();
    sead::FixedSafeString<256> message;

    makeFlagName();
    const auto flag = gdm->getBoolHandle(getFlagName());
    if (flag == ksys::gdt::InvalidHandle) {
        message.format("無効なフラグ名です。");
        return true;
    }

    bool value = false;
    const bool ok = gdm->getBool(flag, &value, true);
    if (value && ok)
        return true;

    if (!gdm->setBoolNoCheck(true, flag))
        message.format("「一度しか変更しない」になっていないか確認してください。");
    return true;
}

bool SetFlag::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SetFlag::loadParams_() {}

}  // namespace uking::action
