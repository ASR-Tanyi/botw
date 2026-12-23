#include "Game/Actor/Behavior/behaviorGuardTgtControl.h"

namespace uking::behavior {

GuardTgtControl::GuardTgtControl(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

GuardTgtControl::~GuardTgtControl() = default;

// FIXME: implement
void GuardTgtControl::enter() {}

// FIXME: implement
void GuardTgtControl::calc() {}

// FIXME: implement
void GuardTgtControl::leave() {}

void GuardTgtControl::loadParams() {
    getStaticParam(&mGuardTgtName_s, "GuardTgtName");
}

}  // namespace uking::behavior
