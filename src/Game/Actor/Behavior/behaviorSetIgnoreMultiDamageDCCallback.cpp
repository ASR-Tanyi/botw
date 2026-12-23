#include "Game/Actor/Behavior/behaviorSetIgnoreMultiDamageDCCallback.h"

namespace uking::behavior {

SetIgnoreMultiDamageDCCallback::SetIgnoreMultiDamageDCCallback(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetIgnoreMultiDamageDCCallback::~SetIgnoreMultiDamageDCCallback() = default;

bool SetIgnoreMultiDamageDCCallback::init_(sead::Heap* heap) {
    if (!SetDamageCallback::init_(heap))
        return false;

    using EnableFlag = uking::act::IgnoreMultiDamageDamageCallback::EnableFlag;
    mDamageCallback.mEnableFlags.change(EnableFlag::Critical, *mEnableCritical_s);
    mDamageCallback.mEnableFlags.change(EnableFlag::SmallHit, *mEnableSmallHit_s);
    mDamageCallback.mEnableFlags.change(EnableFlag::MiddleHit, *mEnableMiddleHit_s);
    mDamageCallback.mEnableFlags.change(EnableFlag::LargeHit, *mEnableLargeHit_s);
    mDamageCallback.mEnableFlags.change(EnableFlag::BlowOff, *mEnableBlowOff_s);
    mDamageCallback.mEnableFlags.change(EnableFlag::Gust, *mEnableGust_s);
    return true;
}

void SetIgnoreMultiDamageDCCallback::enter() {
    SetDamageCallback::enter();
}

void SetIgnoreMultiDamageDCCallback::calc() {
    SetDamageCallback::calc();
}

void SetIgnoreMultiDamageDCCallback::leave() {
    SetDamageCallback::leave();
}

void SetIgnoreMultiDamageDCCallback::loadParams() {
    SetDamageCallback::loadParams();
    getStaticParam(&mEnableCritical_s, "EnableCritical");
    getStaticParam(&mEnableSmallHit_s, "EnableSmallHit");
    getStaticParam(&mEnableMiddleHit_s, "EnableMiddleHit");
    getStaticParam(&mEnableLargeHit_s, "EnableLargeHit");
    getStaticParam(&mEnableBlowOff_s, "EnableBlowOff");
    getStaticParam(&mEnableGust_s, "EnableGust");
}

}  // namespace uking::behavior
