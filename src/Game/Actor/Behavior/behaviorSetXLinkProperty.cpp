#include "Game/Actor/Behavior/behaviorSetXLinkProperty.h"

namespace uking::behavior {

SetXLinkProperty::SetXLinkProperty(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SetXLinkProperty::~SetXLinkProperty() = default;

bool SetXLinkProperty::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetXLinkProperty::enter() {}

void SetXLinkProperty::calc() {}

// FIXME: implement
void SetXLinkProperty::leave() {}

void SetXLinkProperty::loadParams() {
    getStaticParam(&mPropertyIndex_s, "PropertyIndex");
    getStaticParam(&mValue_s, "Value");
    getStaticParam(&mResetValue_s, "ResetValue");
}

}  // namespace uking::behavior
