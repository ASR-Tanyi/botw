#include "Game/Actor/AI/aiTargetPosLostCheck.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetPosLostCheck::TargetPosLostCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetPosLostCheck::~TargetPosLostCheck() = default;

bool TargetPosLostCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetPosLostCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 time = *mLostTimer_s;
    mLostTimer.setRange(time, time * 1.1f);
    mLostTimer.reset();

    ksys::act::ai::InlineParamPack child_params;
    child_params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("発見行動", &child_params);
}

void TargetPosLostCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetPosLostCheck::calc_() {
    mLostTimer.updateOrReset(
        act::cannotSeeEnemyTarget(mActor, *mLostRange_s, *mLostVMin_s, *mLostVMax_s));

    auto* child = getCurrentChild();
    if (child->isChangeable() && mLostTimer.hasEnded())
        setFailed();
    child->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void TargetPosLostCheck::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostRange_s, "LostRange");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
