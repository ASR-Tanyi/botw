#include "Game/Actor/AI/aiLynelEscapeFromTarget.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

LynelEscapeFromTarget::LynelEscapeFromTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelEscapeFromTarget::~LynelEscapeFromTarget() = default;

bool LynelEscapeFromTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LynelEscapeFromTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 time = *mKeepTime_s;
    mKeepTimer.setRange(time, time);
    mKeepTimer.reset();

    sead::Vector3f pos;
    if (tryCalcEscapePosWithRotations(&pos)) {
        changeToEscapeMove(pos);
    } else {
        ksys::act::ai::InlineParamPack child_params;
        child_params.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("逃走不能", &child_params);
    }
}

void LynelEscapeFromTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

inline void LynelEscapeFromTarget::changeToEscapeMove(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("逃走移動", &params);
}

bool LynelEscapeFromTarget::tryCalcEscapePosWithRotations(sead::Vector3f* pos) {
    sead::Vector3f current_pos;
    mActor->getMtx().getTranslation(current_pos);
    const auto& target_pos = *mTargetPos_d;
    sead::Vector3f dir = current_pos;
    dir -= target_pos;
    dir.y = 0;
    dir.normalize();

    if (calcEscapePosAlongNavMesh(pos, current_pos, dir))
        return true;
    ksys::util::rotateY(&dir, sead::Mathf::deg2rad(45));
    if (calcEscapePosAlongNavMesh(pos, current_pos, dir))
        return true;
    ksys::util::rotateY(&dir, sead::Mathf::deg2rad(-90));
    return calcEscapePosAlongNavMesh(pos, current_pos, dir);
}

void LynelEscapeFromTarget::calc_() {
    const f32 distance = (mActor->getMtx().getTranslation() - *mTargetPos_d).length();
    const f32 min_distance = *mSpaceDistMin_s;
    const bool is_far = distance > min_distance;
    mKeepTimer.updateOrReset(is_far);

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("逃走移動")) {
            if (is_far || child->isFinished())
                setFinished();
            else
                setFailed();
        } else if (isCurrentChild("逃走不能")) {
            sead::Vector3f pos;
            if (is_far)
                setFinished();
            else if (tryCalcEscapePosWithRotations(&pos))
                changeToEscapeMove(pos);
            else
                setFailed();
        }
    } else if (child->isChangeable()) {
        if (mKeepTimer.hasEnded()) {
            setFinished();
            return;
        }
        sead::Vector3f pos;
        if (isCurrentChild("逃走不能") && tryCalcEscapePosWithRotations(&pos))
            changeToEscapeMove(pos);
    }
}

bool LynelEscapeFromTarget::calcEscapePosAlongNavMesh(sead::Vector3f* escape_pos,
                                                      const sead::Vector3f& pos,
                                                      const sead::Vector3f& dir) {
    sead::Vector3f dest_pos;
    dest_pos.set(dir);
    dest_pos *= *mSpaceDist_s;
    dest_pos += pos;

    sead::Vector3f hit_pos;
    if (act::checkNavMeshLineOfSightInDir(mActor, pos, dest_pos, &hit_pos, -1, -1, -1)) {
        *escape_pos = dest_pos;
        return true;
    }
    if ((hit_pos - pos).length() > *mMoveDistMin_s) {
        *escape_pos = hit_pos;
        return true;
    }
    return false;
}

void LynelEscapeFromTarget::loadParams_() {
    getStaticParam(&mKeepTime_s, "KeepTime");
    getStaticParam(&mSpaceDistMin_s, "SpaceDistMin");
    getStaticParam(&mSpaceDist_s, "SpaceDist");
    getStaticParam(&mMoveDistMin_s, "MoveDistMin");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
