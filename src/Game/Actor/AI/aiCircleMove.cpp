#include "Game/Actor/AI/aiCircleMove.h"
#include <cmath>
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

CircleMove::CircleMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

CircleMove::~CircleMove() = default;

bool CircleMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void CircleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void CircleMove::calc_() {
    ksys::act::ai::Ai::calc_();
}

void CircleMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void CircleMove::updateChildTargetPos(const sead::Vector3f& pos) {
    getCurrentChild()->setDynamicParam(pos, "TargetPos");
}

void CircleMove::calcCirclePos(sead::Vector3f* pos, f32 angle, f32 radius) const {
    if (!pos)
        return;
    getCenterPos(pos);
    pos->x += std::sin(angle) * radius;
    pos->z += std::cos(angle) * radius;
}

void CircleMove::loadParams_() {
    getStaticParam(&mDirection_s, "Direction");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mRadiusMargin_s, "RadiusMargin");
    getStaticParam(&mSpeed_s, "Speed");
}

}  // namespace uking::ai
