#include "Game/Actor/Action/actionDisappearNumTargets.h"
#include "Game/UI/uiUtils.h"

namespace uking::action {

DisappearNumTargets::DisappearNumTargets(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DisappearNumTargets::~DisappearNumTargets() = default;

bool DisappearNumTargets::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool DisappearNumTargets::oneShot_() {
    ui::closeMiniGameNumTargetsPart();
    return true;
}

void DisappearNumTargets::loadParams_() {}

}  // namespace uking::action
