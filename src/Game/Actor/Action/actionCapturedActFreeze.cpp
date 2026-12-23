#include "Game/Actor/Action/actionCapturedActFreeze.h"
#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

CapturedActFreeze::CapturedActFreeze(const InitArg& arg) : Freeze(arg) {}

CapturedActFreeze::~CapturedActFreeze() = default;

bool CapturedActFreeze::init_(sead::Heap* heap) {
    return Freeze::init_(heap);
}

void CapturedActFreeze::enter_(ksys::act::ai::InlineParamPack* params) {
    Freeze::enter_(params);
}

void CapturedActFreeze::leave_() {
    for (s32 i = 0; i < mActor->getASList()->getNumSeqBanks(0); ++i)
        mActor->getASList()->callPlayer(0, i, &ksys::as::ASPlayer::setRateMaybe, 1.0f);
    Freeze::leave_();
}

void CapturedActFreeze::loadParams_() {
    Freeze::loadParams_();
    getStaticParam(&mPauseDelayFrames_s, "PauseDelayFrames");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

void CapturedActFreeze::calc_() {
    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon()) {
        for (s32 i = 0; i < mActor->getASList()->getNumSeqBanks(0); ++i)
            mActor->getASList()->callPlayer(0, i, &ksys::as::ASPlayer::setRateMaybe, 0.0f);
        mTimer.reset(1.0f, 0.0f);
    }
    Freeze::calc_();
}

}  // namespace uking::action
