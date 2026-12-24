#include "Game/Actor/Action/actionCapturedActElectricParalyisis.h"
#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

CapturedActElectricParalyisis::CapturedActElectricParalyisis(const InitArg& arg)
    : ElectricParalysis(arg) {}

CapturedActElectricParalyisis::~CapturedActElectricParalyisis() = default;

bool CapturedActElectricParalyisis::init_(sead::Heap* heap) {
    return ElectricParalysis::init_(heap);
}

void CapturedActElectricParalyisis::enter_(ksys::act::ai::InlineParamPack* params) {
    ElectricParalysis::enter_(params);
    const f32 delay = *mPauseDelayFrames_s;
    if (delay < 0.0f)
        mTimer.reset(1.0f, 0.0f);
    else
        mTimer.reset(delay);
}

void CapturedActElectricParalyisis::leave_() {
    for (s32 i = 0; i < mActor->getASList()->getNumSeqBanks(0); ++i)
        mActor->getASList()->callPlayer(0, i, &ksys::as::ASPlayer::setRateMaybe, 1.0f);
    ElectricParalysis::leave_();
}

void CapturedActElectricParalyisis::loadParams_() {
    ElectricParalysis::loadParams_();
    getStaticParam(&mPauseDelayFrames_s, "PauseDelayFrames");
}

void CapturedActElectricParalyisis::calc_() {
    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon()) {
        for (s32 i = 0; i < mActor->getASList()->getNumSeqBanks(0); ++i)
            mActor->getASList()->callPlayer(0, i, &ksys::as::ASPlayer::setRateMaybe, 0.0f);
        mTimer.reset(1.0f, 0.0f);
    }
    ElectricParalysis::calc_();
}

}  // namespace uking::action
