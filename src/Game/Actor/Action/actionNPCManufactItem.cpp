#include "Game/Actor/Action/actionNPCManufactItem.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::action {

NPCManufactItem::NPCManufactItem(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCManufactItem::~NPCManufactItem() = default;

bool NPCManufactItem::oneShot_() {
    const char* name;
    ksys::gdt::getFlag_PlacedItemName(&name);
    ui::npcManufactItem(name);
    ksys::gdt::resetFlag_PlacedItemName();
    return true;
}

}  // namespace uking::action
