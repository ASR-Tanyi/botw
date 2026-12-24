#include "Game/Actor/AI/aiMoveAroundTarget.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

MoveAroundTarget::MoveAroundTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

MoveAroundTarget::~MoveAroundTarget() = default;

bool MoveAroundTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void MoveAroundTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    _68.reset(-1);
    mRange.reset(*mStartRange_s, *mChangeRangeRate_s);
    const s32 time = *mTurnTimeBase_s;
    mTurnTimer.setRange(time, time + *mTurnTimeRand_s);
    mTurnTimer.reset();
    changeToCirclingMove();
}

void MoveAroundTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void MoveAroundTarget::changeToCirclingMove() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(calcNextCirclingTargetPos(), "TargetPos", -1);
    changeChild("移動", &params);
}

void MoveAroundTarget::calc_() {
    sead::Vector3f target_pos;
    if (!(_68.value <= sead::Mathf::epsilon()) &&
        act::checkNavMeshLineOfSightTo(mActor, mMovePos, nullptr, -1)) {
        target_pos = mMovePos;
        _68.update();
        mFlags.reset(Flag::Changeable);
    } else {
        target_pos = calcNextCirclingTargetPos();
        mFlags.set(Flag::Changeable);
        if (mRange.value > *mEndRange_s * 0.95f)
            mRange.update();
    }
    getCurrentChild()->setDynamicParam(target_pos, "TargetPos");
}

bool MoveAroundTarget::isChangeable() const {
    return mFlags.isOn(Flag::Changeable) && ksys::act::ai::Ai::isChangeable();
}

// NON_MATCHING: regalloc and instruction order around the angle
sead::Vector3f MoveAroundTarget::calcNextCirclingTargetPos() {
    sead::Vector3f result;
    mTurnTimer.update();

    auto* actor = mActor;
    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    sead::Vector3f target_pos;
    target_pos = *mTargetPos_d;

    sead::Vector3f front;
    actor->getMtx().getBase(front, 2);
    front.normalize();
    sead::Vector3f dir = target_pos - pos;
    dir.y = 0;
    dir.normalize();

    const f32 cross = -front.x * dir.z + front.z * dir.x;
    const f32 angle = cross >= 0 ? sead::Mathf::deg2rad(40) : sead::Mathf::deg2rad(-40);
    sead::Vector3f side = -dir;
    sead::Matrix34f mtx;
    mtx.makeR({0, angle, 0});
    side.rotate(mtx);
    side.normalize();

    result = target_pos + side * mRange.value;
    sead::Vector3f hit_pos;
    if (!act::checkNavMeshLineOfSightInDir(actor, result, &hit_pos, -1, -1, -1)) {
        f32 time = 20;
        sead::Vector3f end_hit_pos;
        sead::Vector3f new_pos = target_pos + side * mRange.value * 0.9f;
        sead::Vector3f move_dir = new_pos - pos;
        move_dir.normalize();
        sead::Vector3f end_pos = new_pos + move_dir;
        if (!act::checkNavMeshLineOfSightInDir(actor, end_pos, &end_hit_pos, -1, -1, -1)) {
            new_pos = target_pos + side * mRange.value * 1.6f;
            sead::Vector3f new_move_dir = new_pos - pos;
            new_move_dir.normalize();
            end_pos = new_pos + new_move_dir;
            if (!act::checkNavMeshLineOfSightInDir(actor, end_pos, &end_hit_pos, -1, -1, -1)) {
                new_pos = calcCirclingPos(angle, pos, target_pos);
                time = 5;
            }
        }
        result = new_pos;
        mMovePos = result;
        _68.value = _68.previous_value = time;
        _68.rate = -1;
    } else if (!mTurnTimer.hasEnded()) {
        _68.reset(-1);
    } else {
        result = calcCirclingPos(angle, pos, target_pos);
        mMovePos = result;
        _68.reset(20);
    }
    return result;
}

sead::Vector3f MoveAroundTarget::calcCirclingPos(f32 angle, const sead::Vector3f& pos,
                                                 const sead::Vector3f& target_pos) {
    mTurnTimer.reset();

    sead::Vector3f dir = pos - target_pos;
    dir.y = 0;
    const f32 distance = dir.normalize();
    if (distance > mRange.value * 1.1f) {
        sead::Matrix34f mtx;
        mtx.makeR({0, -angle, 0});
        dir.rotate(mtx);
        const f32 range = mRange.value;
        const f32 length = dir.length();
        if (length > 0) {
            const f32 scale = range / length;
            dir.set(scale * dir.x, scale * dir.y, scale * dir.z);
        }
        return dir + target_pos;
    }
    return dir * 3.0f + pos;
}

void MoveAroundTarget::loadParams_() {
    getStaticParam(&mTurnTimeBase_s, "TurnTimeBase");
    getStaticParam(&mTurnTimeRand_s, "TurnTimeRand");
    getStaticParam(&mStartRange_s, "StartRange");
    getStaticParam(&mEndRange_s, "EndRange");
    getStaticParam(&mChangeRangeRate_s, "ChangeRangeRate");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
