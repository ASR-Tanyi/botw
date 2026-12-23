#include "Game/Actor/Action/actionNPCBuyItem.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

NPCBuyItem::NPCBuyItem(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCBuyItem::~NPCBuyItem() = default;

bool NPCBuyItem::oneShot_() {
    ui::npcBuyItemImpl();
    return true;
}

}  // namespace uking::action
