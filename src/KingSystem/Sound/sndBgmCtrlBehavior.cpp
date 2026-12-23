#include "KingSystem/Sound/sndBgmCtrlBehavior.h"

namespace ksys::snd {

BgmCtrlBehavior::BgmCtrlBehavior(const InitArg& arg) : act::ai::Behavior(arg) {}

BgmCtrlBehavior::~BgmCtrlBehavior() = default;

bool BgmCtrlBehavior::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void BgmCtrlBehavior::enter() {}

void BgmCtrlBehavior::calc() {}

void BgmCtrlBehavior::leave() {}

void BgmCtrlBehavior::loadParams() {
    getStaticParam(&mFadeTime_s, "FadeTime");
    getStaticParam(&mCtrlType_s, "CtrlType");
    getStaticParam(&mBgmName_s, "BgmName");
}

}  // namespace ksys::snd
