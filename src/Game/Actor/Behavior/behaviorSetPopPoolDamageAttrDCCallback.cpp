#include "Game/Actor/Behavior/behaviorSetPopPoolDamageAttrDCCallback.h"

namespace uking::behavior {

SetPopPoolDamageAttrDCCallback::SetPopPoolDamageAttrDCCallback(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetPopPoolDamageAttrDCCallback::~SetPopPoolDamageAttrDCCallback() = default;

bool SetPopPoolDamageAttrDCCallback::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

// FIXME: implement
void SetPopPoolDamageAttrDCCallback::enter() {}

void SetPopPoolDamageAttrDCCallback::calc() {
    SetDamageCallback::calc();
}

void SetPopPoolDamageAttrDCCallback::leave() {
    SetDamageCallback::leave();
}

void SetPopPoolDamageAttrDCCallback::loadParams() {
    SetDamageCallback::loadParams();
    getStaticParam(&mAttrForSmall_s, "AttrForSmall");
    getStaticParam(&mAttrForFinish_s, "AttrForFinish");
}

}  // namespace uking::behavior
