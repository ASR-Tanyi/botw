#include "Game/Actor/AI/aiKeepBackSelect.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

KeepBackSelect::KeepBackSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

KeepBackSelect::~KeepBackSelect() = default;

bool KeepBackSelect::init_(sead::Heap* heap) {
    if (!mNodeName_s.isEmpty()) {
        auto* model = mActor->getModel();
        mBoneKey.search(model, mNodeName_s);
    }
    return true;
}

void KeepBackSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 time = *mKeepTime_s;
    mKeepTimer.setRange(time, time);
    mKeepTimer.reset();
    changeChild("角度内", params);
}

void KeepBackSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void KeepBackSelect::calc_() {
    if (isCurrentChild("角度内"))
        mKeepTimer.updateOrReset(isTargetOutsideFrontCone());

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        mKeepTimer.reset();
        changeChild("角度内");
    } else if (child->isChangeable() && isCurrentChild("角度内") && mKeepTimer.hasEnded()) {
        changeChild("角度外");
    }
}

void KeepBackSelect::loadParams_() {
    getStaticParam(&mKeepTime_s, "KeepTime");
    getStaticParam(&mBaseAxis_s, "BaseAxis");
    getStaticParam(&mBackAngle_s, "BackAngle");
    getStaticParam(&mXZOnly_s, "XZOnly");
    getStaticParam(&mNodeName_s, "NodeName");
    getStaticParam(&mLocalOffset_s, "LocalOffset");
}

}  // namespace uking::ai
