#include "Game/Actor/Behavior/behaviorSubAS.h"

namespace uking::behavior {

SubAS::SubAS(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SubAS::~SubAS() = default;

bool SubAS::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SubAS::enter() {}

// FIXME: implement
void SubAS::setASIfDifferent(const sead::SafeString& name) {}

void SubAS::calc() {}

// FIXME: implement
void SubAS::leave() {}

void SubAS::loadParams() {
    getStaticParam(&mSeqBankIdx_s, "SeqBankIdx");
    getStaticParam(&mTargetIdx_s, "TargetIdx");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mEnterASName_s, "EnterASName");
    getStaticParam(&mLeaveASName_s, "LeaveASName");
}

}  // namespace uking::behavior
