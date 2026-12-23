#include "Game/Actor/Behavior/behaviorSetPopPoolDamageAttrDCCallback.h"

namespace uking::behavior {

static s32 convertAttr(s32 attr) {
    switch (attr) {
    case -1:
        return -1;
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 5;
    case 3:
        return 17;
    case 4:
        return 21;
    case 5:
        return 22;
    default:
        return -1;
    }
}

SetPopPoolDamageAttrDCCallback::SetPopPoolDamageAttrDCCallback(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetPopPoolDamageAttrDCCallback::~SetPopPoolDamageAttrDCCallback() = default;

bool SetPopPoolDamageAttrDCCallback::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetPopPoolDamageAttrDCCallback::enter() {
    mDamageCallback.mAttrForSmall = convertAttr(*mAttrForSmall_s);
    mDamageCallback.mAttrForFinish = convertAttr(*mAttrForFinish_s);
    SetDamageCallback::enter();
}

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
