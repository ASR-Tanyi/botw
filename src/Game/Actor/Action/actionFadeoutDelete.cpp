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

void FadeoutDelete::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
