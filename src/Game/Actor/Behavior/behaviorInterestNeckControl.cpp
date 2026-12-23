#include "Game/Actor/Behavior/behaviorInterestNeckControl.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"

namespace uking::behavior {

InterestNeckControl::InterestNeckControl(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

InterestNeckControl::~InterestNeckControl() = default;

bool InterestNeckControl::init_(sead::Heap* heap) {
    auto* global = ksys::act::GlobalParameter::instance();
    mIgnorePlayerTime = global->getGlobalParam()->mNPCIgnorePlayerTime.ref();
    mCancelIgnorePlayerTime = global->getGlobalParam()->mNPCCancelIgnorePlayerTime.ref();
    mIgnorePlayerTimer.reset(mIgnorePlayerTime);
    mCancelIgnorePlayerTimer.reset(-1.0f, 0.0f);
    return true;
}

// FIXME: implement
void InterestNeckControl::enter() {}

// FIXME: implement
void InterestNeckControl::calc() {}

// FIXME: implement
void InterestNeckControl::leave() {}

void InterestNeckControl::loadParams() {
    getStaticParam(&mIgnorePlayerByTimePass_s, "IgnorePlayerByTimePass");
}

}  // namespace uking::behavior
