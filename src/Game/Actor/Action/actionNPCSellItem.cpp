#include "Game/Actor/Action/actionNPCSellItem.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

NPCSellItem::NPCSellItem(const InitArg& arg) : ksys::act::ai::Action(arg) {}

NPCSellItem::~NPCSellItem() = default;

bool NPCSellItem::oneShot_() {
    ui::npcSellItemImpl();
    return true;
}

}  // namespace uking::action
