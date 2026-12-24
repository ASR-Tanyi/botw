#include "Game/Actor/AI/aiNewRangeSelect.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::ai {

NewRangeSelect::NewRangeSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NewRangeSelect::~NewRangeSelect() = default;

bool NewRangeSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NewRangeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    selectRangeChild(params);
}

void NewRangeSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed() || !child->isChangeable())
        return;
    if (*mIsSelectEveryFrame_s)
        selectRangeChild(nullptr);
}

void NewRangeSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

f32 NewRangeSelect::getRangeThreshold() {
    return *mFarDist_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
}

void NewRangeSelect::selectRangeChild(ksys::act::ai::InlineParamPack* params) {
    if (getDistance() < getRangeThreshold() || shouldForceNear()) {
        if (getCurrentChild() && isCurrentChild("近距離"))
            return;
        onSelectNearMaybe();
        changeChild("近距離", params);
    } else {
        if (getCurrentChild() && isCurrentChild("遠距離"))
            return;
        onSelectFarMaybe();
        changeChild("遠距離", params);
    }
}

void NewRangeSelect::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mIsSelectEveryFrame_s, "IsSelectEveryFrame");
}

}  // namespace uking::ai
