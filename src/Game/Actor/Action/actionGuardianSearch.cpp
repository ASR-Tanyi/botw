#include "Game/Actor/Action/actionGuardianSearch.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

GuardianSearch::GuardianSearch(const InitArg& arg) : GuardianActionBase(arg) {}

GuardianSearch::~GuardianSearch() = default;

bool GuardianSearch::init_(sead::Heap* heap) {
    return GuardianActionBase::init_(heap);
}

// NON_MATCHING: the mode is selected with different conditional instructions
void GuardianSearch::enter_(ksys::act::ai::InlineParamPack* params) {
    GuardianActionBase::enter_(params);
    playAS("Wait", true, 0, 0, -1.0f);
    mTimer = *mWaitFrame_s;
    mFlags.set(Flag::Changeable);
    if (auto* guardian = getGuardianActor()) {
        const bool lost = *mLost_s;
        s32 mode = lost ? 6 : 1;
        if (mode == guardian->getMode() && lost)
            mode = 7;
        guardian->setMode(mode);
    }
}

void GuardianSearch::leave_() {
    GuardianActionBase::leave_();
}

void GuardianSearch::loadParams_() {
    GuardianActionBase::loadParams_();
    getStaticParam(&mWaitFrame_s, "WaitFrame");
    getStaticParam(&mLost_s, "Lost");
}

void GuardianSearch::calc_() {
    GuardianActionBase::calc_();
    ksys::Timer::update(&mTimer, -1.0f);
    if (mTimer <= 0)
        setFinished();
}

}  // namespace uking::action
