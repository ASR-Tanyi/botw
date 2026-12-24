#include "Game/Actor/AI/aiInsectRoam.h"

namespace uking::ai {

InsectRoam::InsectRoam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

InsectRoam::~InsectRoam() = default;

bool InsectRoam::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void InsectRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void InsectRoam::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("徘徊歩行")) {
            _60 = child->isFailed();
            changeChild("徘徊待機");
        } else {
            isCurrentChild("徘徊待機");
            changeToWanderWalkChild();
        }
    }
    if (!isCurrentChild("徘徊歩行") || !(*mMoveSpeed_s > 0.0f)) {
    } else {
        _a4.update();
        if (!(_a4.value <= 1.1920929e-07f) || !child->isChangeable()) {
        } else {
            _a0 = -1.0f;
            _98 = nullptr;
            _60 = true;
            changeChild("徘徊待機");
        }
    }
}

void InsectRoam::leave_() {
    ksys::act::ai::Ai::leave_();
}

void InsectRoam::loadParams_() {
    getStaticParam(&mTerritoryRadius_s, "TerritoryRadius");
    getStaticParam(&mTerritoryRadiusRnd_s, "TerritoryRadiusRnd");
    getStaticParam(&mMoveDist_s, "MoveDist");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
