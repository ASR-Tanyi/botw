#include "Game/Actor/Behavior/behaviorGreatGoddesStatueLightEffect.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::behavior {

GreatGoddesStatueLightEffect::GreatGoddesStatueLightEffect(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

GreatGoddesStatueLightEffect::~GreatGoddesStatueLightEffect() = default;

bool GreatGoddesStatueLightEffect::init_(sead::Heap* heap) {
    return true;
}

void GreatGoddesStatueLightEffect::enter() {}

void GreatGoddesStatueLightEffect::calc() {
    auto* gdm = ksys::gdt::Manager::instance();
    bool value = false;
    if (gdm && gdm->getParamBypassPerm().get().getBool(&value, mFlagName_s) && value)
        mActor->xlinkEventOn(25, 1, false);
}

void GreatGoddesStatueLightEffect::leave() {}

void GreatGoddesStatueLightEffect::loadParams() {
    getStaticParam(&mFlagName_s, "FlagName");
}

}  // namespace uking::behavior
