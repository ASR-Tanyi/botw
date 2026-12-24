#include "Game/Actor/AI/aiBezierRailMove.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

BezierRailMove::BezierRailMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

BezierRailMove::~BezierRailMove() = default;

bool BezierRailMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void BezierRailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void BezierRailMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void BezierRailMove::loadParams_() {
    getStaticParam(&mIsIgnoreNoWaitStopPoint_s, "IsIgnoreNoWaitStopPoint");
}

void BezierRailMove::changeToStopAtCurrentPos() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "DynStopPos", -1);
    params.addFloat(9999.0f, "DynStopTime", -1);
    changeChild("停止", &params);
    setFailed();
}

}  // namespace uking::ai
