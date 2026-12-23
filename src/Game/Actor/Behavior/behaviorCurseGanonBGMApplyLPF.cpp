#include "Game/Actor/Behavior/behaviorCurseGanonBGMApplyLPF.h"

namespace uking::behavior {

CurseGanonBGMApplyLPF::CurseGanonBGMApplyLPF(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

CurseGanonBGMApplyLPF::~CurseGanonBGMApplyLPF() = default;

bool CurseGanonBGMApplyLPF::init_(sead::Heap* heap) {
    return true;
}

void CurseGanonBGMApplyLPF::enter() {
    _30 = nullptr;
}

// FIXME: implement
void CurseGanonBGMApplyLPF::calc() {}

void CurseGanonBGMApplyLPF::leave() {
    _30 = nullptr;
}

void CurseGanonBGMApplyLPF::loadParams() {
    getStaticParam(&mLPF_s, "LPF");
}

}  // namespace uking::behavior
