#include "Game/Actor/AI/aiWizzrobeCircleMove.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

WizzrobeCircleMove::WizzrobeCircleMove(const InitArg& arg) : CircleMoveTarget(arg) {}

WizzrobeCircleMove::~WizzrobeCircleMove() = default;

bool WizzrobeCircleMove::init_(sead::Heap* heap) {
    return CircleMoveTarget::init_(heap);
}

void WizzrobeCircleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    CircleMoveTarget::enter_(params);
}

void WizzrobeCircleMove::leave_() {
    CircleMoveTarget::leave_();
}

void WizzrobeCircleMove::changeToMoveChild(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack params;
    sead::Vector3f att_pos;
    getCenterPos(&att_pos);
    if (!*mIsAttCentral_s)
        att_pos = pos + (pos - att_pos);
    params.addVec3(att_pos, "AttPos", -1);
    params.addVec3(pos, "TargetPos", -1);
    changeChild("移動", &params);
}

void WizzrobeCircleMove::updateChildTargetPos(const sead::Vector3f& pos) {
    auto* child = getCurrentChild();
    sead::Vector3f att_pos;
    getCenterPos(&att_pos);
    if (!*mIsAttCentral_s)
        att_pos = pos + (pos - att_pos);
    child->setDynamicParam(att_pos, "AttPos");
    child->setDynamicParam(pos, "TargetPos");
}

f32 WizzrobeCircleMove::getCircleRadius() const {
    f32 radius = *mFinRadius_s;
    if (!_88)
        radius += (*mRadius_s - radius) * (mRadiusTimer.value / *mRadiusTimer_s);
    return radius;
}

void WizzrobeCircleMove::loadParams_() {
    CircleMoveTarget::loadParams_();
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mRadiusTimer_s, "RadiusTimer");
    getStaticParam(&mEndTimer_s, "EndTimer");
    getStaticParam(&mIsAttCentral_s, "IsAttCentral");
}

}  // namespace uking::ai
