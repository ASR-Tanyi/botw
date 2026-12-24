#include "Game/Actor/AI/aiTimidityEnemyDrawback.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TimidityEnemyDrawback::TimidityEnemyDrawback(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TimidityEnemyDrawback::~TimidityEnemyDrawback() = default;

bool TimidityEnemyDrawback::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TimidityEnemyDrawback::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.setRange(6, 15);
    if (isTargetTooClose()) {
        if (canEscape())
            changeToEscape();
        else
            changeToPanic();
    } else {
        changeToGuard();
    }
}

void TimidityEnemyDrawback::leave_() {
    ksys::act::ai::Ai::leave_();
}

inline bool TimidityEnemyDrawback::isTargetTooClose() const {
    const auto pos = mActor->getMtx().getTranslation();
    const f32 dx = pos.x - mTargetPos_d->x;
    const f32 dz = pos.z - mTargetPos_d->z;
    return sead::Mathf::sqrt(dx * dx + dz * dz) < *mEscapeDist_s;
}

inline bool TimidityEnemyDrawback::canEscape() const {
    auto* actor = mActor;
    if (!actor)
        return false;
    sead::Vector3f home_pos;
    actor->getHomePos(&home_pos);
    const auto pos = actor->getMtx().getTranslation();
    const f32 dx = home_pos.x - pos.x;
    const f32 dz = home_pos.z - pos.z;
    return sead::Mathf::sqrt(dx * dx + dz * dz) <= *mEscapeDistFromHome_s;
}

inline void TimidityEnemyDrawback::changeToEscape() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("逃走", &params);
}

inline void TimidityEnemyDrawback::changeToPanic() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("発狂", &params);
}

inline void TimidityEnemyDrawback::changeToGuard() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("警戒", &params);
}

void TimidityEnemyDrawback::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("逃走")) {
            if (isTargetTooClose()) {
                _74 = true;
                changeToPanic();
            } else {
                changeToGuard();
            }
        } else if (isFinished()) {
            setFinished();
        } else {
            setFailed();
        }
    } else if (child->isChangeable() && !isCurrentChild("逃走")) {
        const bool is_panicking = isCurrentChild("発狂");
        const bool is_target_lost = mTimer.updateOrReset(isTargetOutOfRangeOrOccluded());
        if (is_panicking) {
            if (!is_target_lost)
                child->setDynamicParam(*mTargetPos_d, "TargetPos");
            if (mTimer.hasEnded()) {
                setFinished();
                return;
            }
            if (!isTargetTooClose()) {
                changeToGuard();
            } else if (_74) {
                if (canEscape())
                    changeToEscape();
                else
                    changeToPanic();
            }
        } else {
            if (!is_target_lost)
                child->setDynamicParam(*mTargetPos_d, "TargetPos");
            if (mTimer.hasEnded()) {
                setFinished();
                return;
            }
            if (isTargetTooClose()) {
                if (canEscape())
                    changeToEscape();
                else
                    changeToPanic();
            }
        }
    }

    if (_74 && !isTargetTooClose())
        _74 = false;
}

bool TimidityEnemyDrawback::isTargetOutOfRangeOrOccluded() const {
    sead::Vector3f front;
    sead::Vector3f pos;
    if (auto* awareness = mActor->getAwareness()) {
        awareness->getEyeMtxMaybe().getBase(front, 2);
        pos = awareness->getEyePosMaybe();
    } else {
        mActor->getMtx().getBase(front, 2);
        mActor->getMtx().getTranslation(pos);
    }
    return !act::isPosInConeAndUnobstructed(getEnemyTargetAttentionPos(mActor), pos, front,
                                            *mLostRange_s, *mLostVMin_s, *mLostVMax_s,
                                            sead::Mathf::pi(), sead::Mathf::maxNumber(), 0);
}

void TimidityEnemyDrawback::loadParams_() {
    getStaticParam(&mEscapeDist_s, "EscapeDist");
    getStaticParam(&mEscapeDistFromHome_s, "EscapeDistFromHome");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
