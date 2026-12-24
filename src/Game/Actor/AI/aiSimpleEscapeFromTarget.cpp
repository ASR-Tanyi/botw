#include "Game/Actor/AI/aiSimpleEscapeFromTarget.h"
#include <math/seadMatrix.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

SimpleEscapeFromTarget::SimpleEscapeFromTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SimpleEscapeFromTarget::~SimpleEscapeFromTarget() = default;

bool SimpleEscapeFromTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SimpleEscapeFromTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 time = *mKeepTime_s;
    mKeepTimer.setRange(time, time);
    changeToBackwardMove();
}

void SimpleEscapeFromTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SimpleEscapeFromTarget::changeToBackwardMove() {
    auto* character = mActor->getNavMeshCharacter();
    sead::Vector3f target_pos;
    if ((character && character->getMaterial() == 0x17) || !calcEscapeDestPos(&target_pos)) {
        onEscapeDestNotFound();
        return;
    }

    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("後退移動", &params);
}

void SimpleEscapeFromTarget::calc_() {
    auto* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    mKeepTimer.updateOrReset(isFarFromTargetPosXZ());

    if (child->isFinished() || child->isFailed()) {
        if (!isFarFromTargetPosXZ()) {
            setFailed();
            return;
        }
        finishWithResult(child->isFinished());
    } else if (child->isChangeable() && mKeepTimer.hasEnded()) {
        finishWithResult(true);
        return;
    }
    updateEscapeTargetPos();
}

bool SimpleEscapeFromTarget::isFarFromTargetPosXZ() const {
    const sead::Vector3f target_pos = *mTargetPos_d;
    const auto pos = mActor->getMtx().getTranslation();
    const f32 dx = target_pos.x - pos.x;
    const f32 dz = target_pos.z - pos.z;
    return dx * dx + dz * dz > sead::Mathf::square(*mSpaceDist_s);
}

void SimpleEscapeFromTarget::calcEscapeDir(sead::Vector3f* dir) {
    dir->set(*mTargetPos_d);
    *dir -= mActor->getMtx().getTranslation();
    dir->y = 0;
    dir->normalize();
}

bool SimpleEscapeFromTarget::onEscapeDestNotFound() {
    setFailed();
    return false;
}

bool SimpleEscapeFromTarget::calcEscapeDestPos(sead::Vector3f* pos) {
    sead::Vector3f base_dir;
    calcEscapeDir(&base_dir);
    sead::Vector3f current_pos;
    mActor->getMtx().getTranslation(current_pos);

    sead::Vector3f dir;
    dir = base_dir;
    for (s32 i = 0; i < 4; ++i) {
        if (i != 0)
            rotateEscapeDir(&dir, i);
        if (isEscapeDirReachable(dir)) {
            dir *= *mSpaceDist_s;
            dir += current_pos;
            *pos = dir;
            return true;
        }
    }
    return false;
}

void SimpleEscapeFromTarget::rotateEscapeDir(sead::Vector3f* dir, s32 idx) {
    const s32 sign = idx % 2 ? 1 : -1;
    sead::Matrix34f mtx;
    mtx.makeR({0, sead::Mathf::deg2rad(sign * (idx + 1) * 0.5f), 0});
    dir->rotate(mtx);
}

void SimpleEscapeFromTarget::updateEscapeTargetPos() {
    sead::Vector3f target_pos;
    if (calcEscapeDestPos(&target_pos)) {
        getCurrentChild()->setDynamicParam(target_pos, "TargetPos");
        return;
    }

    auto* character = mActor->getNavMeshCharacter();
    if (character && character->getMaterial() == 0x17)
        onEscapeDestNotFound();
}

bool SimpleEscapeFromTarget::isEscapeDirReachable(const sead::Vector3f& dir) {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    sead::Vector3f target_pos;
    target_pos.set(dir);
    target_pos *= *mSpaceDist_s;
    target_pos += pos;
    return act::checkNavMeshLineOfSightInDir(mActor, pos, target_pos, nullptr, -1, -1, -1);
}

void SimpleEscapeFromTarget::finishWithResult(bool success) {
    if (success)
        setFinished();
    else
        setFailed();
}

void SimpleEscapeFromTarget::loadParams_() {
    getStaticParam(&mKeepTime_s, "KeepTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSpaceDist_s, "SpaceDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
