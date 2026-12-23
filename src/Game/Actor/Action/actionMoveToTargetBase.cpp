#include "Game/Actor/Action/actionMoveToTargetBase.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

MoveToTargetBase::MoveToTargetBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MoveToTargetBase::~MoveToTargetBase() = default;

bool MoveToTargetBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MoveToTargetBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mPos.set(*mDynStartPos_d);
    mFlags.set(Flag::Changeable);
}

void MoveToTargetBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void MoveToTargetBase::loadParams_() {
    getDynamicParam(&mDynTargetPos_d, "DynTargetPos");
    getDynamicParam(&mDynStartPos_d, "DynStartPos");
}

void MoveToTargetBase::calc_() {
    ksys::act::ai::Action::calc_();
}

bool MoveToTargetBase::advancePosTowardTarget(sead::Vector3f* pos,
                                              const sead::Vector3f& target_pos) {
    const f32 step = getMoveSpeed() * ksys::VFR::instance()->getDeltaFrame();
    sead::Vector3f dir = target_pos - *pos;
    const f32 distance = dir.length();
    if (distance <= step) {
        pos->e = target_pos.e;
        return true;
    }
    dir *= 1.0f / distance;
    *pos += dir * step;
    return false;
}

}  // namespace uking::action
