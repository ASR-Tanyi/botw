#include "Game/Actor/AI/aiLynelAttackThroughMove.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

// NON_MATCHING: store order
LynelAttackThroughMove::LynelAttackThroughMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelAttackThroughMove::~LynelAttackThroughMove() = default;

bool LynelAttackThroughMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LynelAttackThroughMove::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    if (auto* character = actor->getNavMeshCharacter()) {
        if (auto* link = getEnemyTargetLink(actor)) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(link, &accessor);
            if (auto* target_character = accessor.getNavMeshCharacter())
                character->setIgnoredCharacterMaybe(target_character);
        }
    }

    const s32 time = *mCliffFailTime_s;
    mCliffFailTimer.setRange(time, time);
    actor->getMtx().getTranslation(mStartPos);
    changeToDrawNear();
}

void LynelAttackThroughMove::leave_() {
    if (auto* character = mActor->getNavMeshCharacter())
        character->clearIgnoredCharacterMaybe();
}

void LynelAttackThroughMove::calcDrawNearPos(sead::Vector3f* pos) const {
    const auto& target_pos = *mTargetPos_d;
    const s32 type = *mSideOffsetDirType_s;
    if (type == 0) {
        *pos = target_pos;
        return;
    }
    sead::Vector3f side;
    mActor->getMtx().getBase(side, 0);
    side.normalize();
    if (type == 2)
        side = -side;
    pos->setScaleAdd(*mSideOffset_s, side, target_pos);
}

void LynelAttackThroughMove::changeToDrawNear() {
    mCliffFailTimer.reset();
    sead::Vector3f pos;
    calcDrawNearPos(&pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("近づき", &params);
}

// NON_MATCHING: regalloc and load order for the dot product
void LynelAttackThroughMove::calc_() {
    auto* child = getCurrentChild();
    const bool is_done = child->isFinished() || child->isFailed();
    if (is_done) {
        if (child->isFailed()) {
            setFailed();
            return;
        }
        if (isCurrentChild("近づき")) {
            calcThroughPos(&mDestPos);
            ksys::act::ai::InlineParamPack params;
            params.addVec3(mDestPos, "TargetPos", -1);
            changeChild("通り過ぎ", &params);
        } else {
            setFinished();
        }
    } else if (child->isChangeable()) {
        if (isCurrentChild("通り過ぎ")) {
            sead::Vector3f pos;
            mActor->getMtx().getTranslation(pos);
            const f32 dx = pos.x - mTargetPos_d->x;
            const f32 dz = pos.z - mTargetPos_d->z;
            if (sead::Mathf::sqrt(dx * dx + dz * dz) > *mThroughDist_s ||
                mActor->getMtx().getBase(2).dot(mDestPos - pos) <= 0) {
                setFinished();
                return;
            }
        } else if (isCurrentChild("近づき") && *mCliffFailTime_s >= 1 &&
                   mCliffFailTimer.hasEnded()) {
            setFailed();
        }
    }

    if (isCurrentChild("近づき")) {
        sead::Vector3f pos;
        calcDrawNearPos(&pos);
        getCurrentChild()->setDynamicParam(pos, "TargetPos");
        if (*mCliffFailTime_s >= 1)
            mCliffFailTimer.updateOrReset(isBlockedTowards(pos));
    }
}

bool LynelAttackThroughMove::isBlockedTowards(const sead::Vector3f& pos) const {
    sead::Vector3f dir = pos - mActor->getMtx().getTranslation();
    dir.y = 0;
    const f32 distance = dir.normalize();
    sead::Vector3f front;
    mActor->getMtx().getBase(front, 2);
    front.y = 0;
    front.normalize();

    const f32 tolerance = *mAcceptableRadius_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
    if (!(front.dot(dir) >= std::cos(*mFrontAngle_s)))
        return false;
    return !act::checkNavMeshLineOfSightAlongDir(mActor, dir, nullptr, distance, tolerance, -1, -1,
                                                 -1);
}

// NON_MATCHING: load order of the actor position
void LynelAttackThroughMove::calcThroughPos(sead::Vector3f* pos) const {
    const auto& target_pos = *mTargetPos_d;
    sead::Vector3f dir;
    if (*mSideOffsetDirType_s != 0) {
        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        const f32 dx = actor_pos.x - target_pos.x;
        const f32 dz = actor_pos.z - target_pos.z;
        if (!(sead::Mathf::sqrt(dx * dx + dz * dz) <= *mSideOffset_s)) {
            dir = target_pos - actor_pos;
            dir.normalize();
        } else {
            mActor->getMtx().getBase(dir, 2);
            dir.normalize();
        }
    } else {
        mActor->getMtx().getBase(dir, 2);
        dir.normalize();
    }

    sead::Vector3f dest_pos;
    dest_pos.setScaleAdd(*mThroughDist_s, dir, target_pos);
    sead::Vector3f hit_pos;
    if (act::checkNavMeshLineOfSightTo(mActor, dest_pos, &hit_pos, -1))
        *pos = dest_pos;
    else
        *pos = hit_pos;
}

void LynelAttackThroughMove::loadParams_() {
    getStaticParam(&mSideOffsetDirType_s, "SideOffsetDirType");
    getStaticParam(&mCliffFailTime_s, "CliffFailTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSideOffset_s, "SideOffset");
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getStaticParam(&mAcceptableRadius_s, "AcceptableRadius");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LynelAttackThroughMove::isFinished() const {
    return mFlags.isOn(Flag::Finished) ||
           (isCurrentChild("通り過ぎ") && getCurrentChild()->isFinished());
}

bool LynelAttackThroughMove::isFailed() const {
    return mFlags.isOn(Flag::Failed) || getCurrentChild()->isFailed();
}

}  // namespace uking::ai
