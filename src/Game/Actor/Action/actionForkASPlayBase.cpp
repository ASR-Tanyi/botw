#include "Game/Actor/Action/actionForkASPlayBase.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkASPlayBase::ForkASPlayBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkASPlayBase::~ForkASPlayBase() = default;

bool ForkASPlayBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkASPlayBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ForkASPlayBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkASPlayBase::loadParams_() {
    getStaticParam(&mEndState_s, "EndState");
    getStaticParam(&mChangeableTiming_s, "ChangeableTiming");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getStaticParam(&mFirstRandomRatio_s, "FirstRandomRatio");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
}

void ForkASPlayBase::calc_() {
    ksys::act::ai::Action::calc_();
}

bool ForkASPlayBase::isChangeable() const {
    switch (*mChangeableTiming_s) {
    case 2:
        if (mActor->getASList()->callPlayer(*mTargetBone_s, *mSeqBank_s,
                                            &ksys::as::ASPlayer::sub_7101162FE8))
            return true;
        break;
    case 3:
        if (!ai::checkASHoldEventActive(mActor, 0x16, nullptr, *mTargetBone_s, *mSeqBank_s))
            return true;
        break;
    }
    return ksys::act::ai::Action::isChangeable();
}

}  // namespace uking::action
