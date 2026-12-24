#include "Game/Actor/AI/aiRangeObstacleCheck.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

RangeObstacleCheck::RangeObstacleCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RangeObstacleCheck::~RangeObstacleCheck() = default;

bool RangeObstacleCheck::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RangeObstacleCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!isTargetOutOfRange())
        changeToInRange();
    else
        changeToOutOfRange();
}

void RangeObstacleCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

inline bool RangeObstacleCheck::isTargetOutOfRange() const {
    auto* actor = mActor;
    if (!actor)
        return false;
    return !act::isPosInConeAndUnobstructed(
        *mTargetPos_d, actor->getMtx(),
        *mRangeDist_s + act::getWeaponAttackRange(actor, *mWeaponIdx_s), *mHeightMin_s,
        *mHeightMax_s, sead::Mathf::pi(), sead::Mathf::maxNumber(), 0.8f);
}

inline void RangeObstacleCheck::changeToInRange() {
    mTimer.setRange(10, 15);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("レンジ内", &params);
}

inline void RangeObstacleCheck::changeToOutOfRange() {
    mTimer.setRange(10, 15);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("レンジ外", &params);
}

void RangeObstacleCheck::calc_() {
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
    if (!getCurrentChild()->isChangeable())
        return;

    const bool was_out_of_range = isCurrentChild("レンジ外");
    const bool is_out_of_range = isTargetOutOfRange();
    if (was_out_of_range) {
        mTimer.updateOrReset(!is_out_of_range);
        if (mTimer.hasEnded())
            changeToInRange();
    } else {
        mTimer.updateOrReset(is_out_of_range);
        if (mTimer.hasEnded())
            changeToOutOfRange();
    }
}

void RangeObstacleCheck::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRangeDist_s, "RangeDist");
    getStaticParam(&mHeightMin_s, "HeightMin");
    getStaticParam(&mHeightMax_s, "HeightMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
