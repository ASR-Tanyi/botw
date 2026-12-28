#include "Game/Actor/AI/aiHiddenOctarockFindPlayer.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Camera/CameraUtil.h"

namespace uking::ai {

HiddenOctarockFindPlayer::HiddenOctarockFindPlayer(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HiddenOctarockFindPlayer::~HiddenOctarockFindPlayer() = default;

bool HiddenOctarockFindPlayer::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HiddenOctarockFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 time = *mLostTimer_s;
    mLostTimer.setRange(time, time * 1.1f);
    mLostTimer.reset();
    const f32 delay = *mNoticeDelayTime_s;
    mNoticeDelayTimer.setRange(delay, delay * 1.1f);
    mNoticeDelayTimer.reset();

    if (isTargetFarAndHidden())
        changeToApproach();
    else
        changeChild("戦闘");
}

void HiddenOctarockFindPlayer::changeToNoticeChild() {
    mActor->m93(4, 0);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("気づき", &params);
}

void HiddenOctarockFindPlayer::leave_() {
    mActor->m93(0, 0.0f);
}

inline bool HiddenOctarockFindPlayer::isInCameraView() const {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    return ksys::cam::isSphereInCameraFrustum(pos, *mActorRadius_s);
}

inline bool HiddenOctarockFindPlayer::isTargetLost() const {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);

    f32 range = 0;
    if (auto* awareness = mActor->getAwareness()) {
        ksys::act::AwarenessWorryParam param;
        auto* sensor = awareness->getSensor(ksys::act::AwarenessSensorType::Worry);
        if (sensor && sensor->getActualParam(&param))
            range = param.range;
    }

    const auto& target_pos = getEnemyTargetPos(mActor);
    const f32 dx = target_pos.x - pos.x;
    const f32 dz = target_pos.z - pos.z;
    return sead::Mathf::sqrt(dx * dx + dz * dz) > range + *mLostDistOffset_s;
}

bool HiddenOctarockFindPlayer::isTargetFarAndHidden() {
    const f32 weapon_idx = *mWeaponIdx_s;
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    const f32 range = act::getWeaponAttackRange(mActor, weapon_idx);
    const f32 distance = (getEnemyTargetPos(mActor) - pos).length();
    if (!(distance >= range + *mFarDist_s))
        return false;
    return !isInCameraView();
}

void HiddenOctarockFindPlayer::changeToApproach() {
    mNoticeDelayTimer.reset();
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("近づき", &params);
}

void HiddenOctarockFindPlayer::calc_() {
    auto* child = getCurrentChild();
    const bool is_done = child->isFinished() || child->isFailed();
    if (is_done) {
        if (child->isFailed()) {
            setFailed();
        } else if (isCurrentChild("近づき")) {
            if (isInCameraView()) {
                changeToNoticeChild();
            } else {
                mActor->m93(0, 0);
                changeChild("隠れる");
            }
        } else if (isCurrentChild("気づき")) {
            mActor->m93(0, 0);
            changeChild("隠れる");
        } else if (isTargetFarAndHidden()) {
            changeToApproach();
        } else {
            changeChild("戦闘");
        }
    } else if (child->isChangeable()) {
        if (mLostTimer.hasEnded() && !isCurrentChild("近づき")) {
            setFailed();
            return;
        }
        if (isCurrentChild("戦闘")) {
            if (isTargetFarAndHidden())
                changeToApproach();
        } else if (isCurrentChild("近づき")) {
            // Nothing to do
        }
    }
    mLostTimer.updateOrReset(isTargetLost());
}

bool HiddenOctarockFindPlayer::isChangeable() const {
    return ksys::act::ai::Ai::isChangeable() && !isCurrentChild("近づき");
}

void HiddenOctarockFindPlayer::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mActorRadius_s, "ActorRadius");
    getStaticParam(&mLostDistOffset_s, "LostDistOffset");
    getStaticParam(&mNoticeDelayTime_s, "NoticeDelayTime");
}

}  // namespace uking::ai
