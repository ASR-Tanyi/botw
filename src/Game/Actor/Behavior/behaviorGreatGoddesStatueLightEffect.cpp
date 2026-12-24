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
    if (!gdm)
        return;
    bool flag = false;
    if (gdm->getParamBypassPerm().get().getBool(&flag, mFlagName_s) && flag)
        mActor->xlinkEventOn(0x19, 1, false);
}

void GreatGoddesStatueLightEffect::leave() {}

void GreatGoddesStatueLightEffect::loadParams() {
    getStaticParam(&mFlagName_s, "FlagName");
}

}  // namespace uking::behavior
