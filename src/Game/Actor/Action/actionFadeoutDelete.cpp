#include "Game/Actor/Action/actionFadeoutDelete.h"
#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

FadeoutDelete::FadeoutDelete(const InitArg& arg) : ksys::act::ai::Action(arg) {}

FadeoutDelete::~FadeoutDelete() = default;

bool FadeoutDelete::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void FadeoutDelete::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(*mFadeoutTime_s);
    if (auto* attention = mActor->getAttention())
        attention->disableAllClients();
}

void FadeoutDelete::leave_() {
    ksys::act::ai::Action::leave_();
}

void FadeoutDelete::loadParams_() {
    getStaticParam(&mFadeoutTime_s, "FadeoutTime");
    getStaticParam(&mDeleteType_s, "DeleteType");
}

// NON_MATCHING: mActor is loaded separately in both branches
void FadeoutDelete::calc_() {
    mTimer.update();
    if (!(mTimer.value <= sead::Mathf::epsilon()))
        return;
    if (*mDeleteType_s != 1)
        mActor->deleteEx(ksys::act::Actor::DeleteType::_1, ksys::act::BaseProc::DeleteReason::_0);
    else
        mActor->deleteEx(ksys::act::Actor::DeleteType::_4, ksys::act::BaseProc::DeleteReason::_0);
}

}  // namespace uking::action
