#include "Game/Actor/AI/aiKeeseSwarmRoam.h"

namespace uking::ai {

KeeseSwarmRoam::KeeseSwarmRoam(const InitArg& arg) : CircleMove(arg) {}

KeeseSwarmRoam::~KeeseSwarmRoam() = default;

bool KeeseSwarmRoam::init_(sead::Heap* heap) {
    if (!CircleMove::init_(heap))
        return false;
    mHeightTable.fill(0.0f);
    return true;
}

void KeeseSwarmRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    CircleMove::enter_(params);
}

void KeeseSwarmRoam::leave_() {
    CircleMove::leave_();
}

void KeeseSwarmRoam::getCenterPos(sead::Vector3f* pos) const {
    if (pos)
        pos->set(*mCentralPos_d);
}

void KeeseSwarmRoam::calcCirclePos(sead::Vector3f* pos, f32 angle, f32 radius) const {
    CircleMove::calcCirclePos(pos, angle, radius);
    if (pos)
        pos->y += interpolateTableByAngle(angle);
}

void KeeseSwarmRoam::loadParams_() {
    CircleMove::loadParams_();
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

}  // namespace uking::ai
