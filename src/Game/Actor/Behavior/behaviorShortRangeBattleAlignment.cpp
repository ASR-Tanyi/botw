#include "Game/Actor/Behavior/behaviorShortRangeBattleAlignment.h"

namespace uking::behavior {

ShortRangeBattleAlignment::ShortRangeBattleAlignment(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

// FIXME: implement
void ShortRangeBattleAlignment::enter() {}

// FIXME: implement
void ShortRangeBattleAlignment::calc() {}

// FIXME: implement
void ShortRangeBattleAlignment::leave() {}

void ShortRangeBattleAlignment::loadParams() {
    getStaticParam(&mMode_s, "Mode");
    getStaticParam(&mOffsetY_s, "OffsetY");
}

}  // namespace uking::behavior
