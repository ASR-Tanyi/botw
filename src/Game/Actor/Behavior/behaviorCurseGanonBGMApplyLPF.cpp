#include "Game/Actor/Behavior/behaviorCurseGanonBGMApplyLPF.h"

namespace uking::behavior {

CurseGanonBGMApplyLPF::CurseGanonBGMApplyLPF(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

CurseGanonBGMApplyLPF::~CurseGanonBGMApplyLPF() = default;

bool CurseGanonBGMApplyLPF::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void CurseGanonBGMApplyLPF::enter() {}

// FIXME: implement
void CurseGanonBGMApplyLPF::calc() {}

// FIXME: implement
void CurseGanonBGMApplyLPF::leave() {}

void CurseGanonBGMApplyLPF::loadParams() {
    getStaticParam(&mLPF_s, "LPF");
}

}  // namespace uking::behavior
