#include "Game/Actor/AI/aiEnemyRoamViewItem.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyRoamViewItem::EnemyRoamViewItem(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyRoamViewItem::~EnemyRoamViewItem() = default;

bool EnemyRoamViewItem::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyRoamViewItem::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mIsChanged_d) {
        ksys::act::ai::InlineParamPack params;
        params.addActor(*mTargetActor_d, "TargetActor", -1);
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("変化感知", &params);
    } else {
        ksys::act::ai::InlineParamPack child_params;
        child_params.addActor(*mTargetActor_d, "TargetActor", -1);
        child_params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("行動", &child_params);
    }
}

void EnemyRoamViewItem::calc_() {
    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed()) {
        child->isChangeable();
    } else if (!isCurrentChild("変化感知")) {
    } else {
        ksys::act::ai::InlineParamPack params;
        params.addActor(*mTargetActor_d, "TargetActor", -1);
        params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("行動", &params);
    }
}

void EnemyRoamViewItem::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyRoamViewItem::loadParams_() {
    getDynamicParam(&mIsChanged_d, "IsChanged");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool EnemyRoamViewItem::isActionChildFailedMaybe() {
    if (isCurrentChild("行動"))
        return getCurrentChild()->isFailed();
    return false;
}

}  // namespace uking::ai
