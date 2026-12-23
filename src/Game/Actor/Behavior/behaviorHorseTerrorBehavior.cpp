#include "Game/Actor/Behavior/behaviorHorseTerrorBehavior.h"

namespace uking::behavior {

HorseTerrorBehavior::HorseTerrorBehavior(const InitArg& arg) : TerrorBehavior(arg) {}

HorseTerrorBehavior::~HorseTerrorBehavior() = default;

bool HorseTerrorBehavior::init_(sead::Heap* heap) {
    return TerrorBehavior::init_(heap);
}

void HorseTerrorBehavior::enter() {
    TerrorBehavior::enter();
}

// FIXME: implement
void HorseTerrorBehavior::calc() {}

void HorseTerrorBehavior::leave() {
    TerrorBehavior::leave();
}

void HorseTerrorBehavior::loadParams() {
    TerrorBehavior::loadParams();
    getStaticParam(&mGear1Level_s, "Gear1Level");
    getStaticParam(&mGear2Level_s, "Gear2Level");
    getStaticParam(&mGear3Level_s, "Gear3Level");
    getStaticParam(&mGearTopLevel_s, "GearTopLevel");
    getStaticParam(&mOffsetDistanceSec_s, "OffsetDistanceSec");
}

}  // namespace uking::behavior
