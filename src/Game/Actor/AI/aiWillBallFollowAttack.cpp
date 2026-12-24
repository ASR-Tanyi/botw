#include "Game/Actor/AI/aiWillBallFollowAttack.h"
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldWeatherMgr.h"

namespace uking::ai {

WillBallFollowAttack::WillBallFollowAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WillBallFollowAttack::~WillBallFollowAttack() = default;

bool WillBallFollowAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WillBallFollowAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mCycleTimer = 0;
    const s32 delay = *mDelayTimer_s;
    mDelayTimer.setRange(delay, delay);
    mDelayTimer.reset();
    _88 = false;
    if (isCloseToTarget())
        changeToStandby();
    else
        changeToHoming();
}

// NON_MATCHING: the address of mCycleTimer is only computed once
void WillBallFollowAttack::calc_() {
    const bool is_close_to_target = isCloseToTarget();
    mDelayTimer.updateOrReset(!is_close_to_target);
    ksys::Timer::update(&mCycleTimer, 1.0f);

    auto* chemical = mActor->getChemicalStuff();
    if (chemical && chemical->isLightningStrikeTarget()) {
        if (is_close_to_target && !_88) {
            sead::DynamicCast<act::DynamicActor>(mActor);
            if (auto* world = ksys::world::Manager::instance()) {
                auto* weather_mgr = world->getWeatherMgr();
                if (weather_mgr && !_88) {
                    weather_mgr->setLightningTimer(weather_mgr->getLightningTimer() +
                                                   *mImmidiateLightningTime_s);
                }
            }
            _88 = true;
        }
    } else {
        _88 = false;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("追尾"))
            changeToStandby();
        else
            setFinished();
    } else if (child->isChangeable()) {
        if (isCurrentChild("待機")) {
            if (mDelayTimer.hasEnded()) {
                changeToHoming();
                return;
            }
        } else if (isCurrentChild("追尾")) {
            if (isCloseToTarget()) {
                changeToStandby();
                return;
            }
        }
    }

    sead::Vector3f target_pos = *mTargetPos_d;
    target_pos.y += calcOffsetY();
    child->setDynamicParam(target_pos, "TargetPos");
}

void WillBallFollowAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

inline f32 WillBallFollowAttack::calcOffsetY() const {
    const f32 amplitude = *mAmplitudeY_s;
    const f32 rate = sead::Mathf::pi2() / *mCycleY_s;
    return amplitude * std::sin(mCycleTimer * rate);
}

inline bool WillBallFollowAttack::isCloseToTarget() const {
    sead::Vector3f target_pos = *mTargetPos_d;
    target_pos.y += calcOffsetY();
    const auto pos = mActor->getMtx().getTranslation();
    const f32 dx = target_pos.x - pos.x;
    const f32 dz = target_pos.z - pos.z;
    if (!(sead::Mathf::sqrt(dx * dx + dz * dz) < *mImmidiateLightningXZ_s))
        return false;
    return sead::Mathf::abs(pos.y - target_pos.y) < *mImmidiateLightningY_s;
}

void WillBallFollowAttack::changeToStandby() {
    sead::Vector3f target_pos;
    target_pos.set(*mTargetPos_d);
    target_pos.y += calcOffsetY();
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    params.addVec3(*mCenterPos_d, "CenterPos", -1);
    changeChild("待機", &params);
}

void WillBallFollowAttack::changeToHoming() {
    sead::Vector3f target_pos;
    target_pos.set(*mTargetPos_d);
    target_pos.y += calcOffsetY();
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    params.addVec3(*mCenterPos_d, "CenterPos", -1);
    addChildParams(&params);
    changeChild("追尾", &params);
}

void WillBallFollowAttack::loadParams_() {
    getStaticParam(&mImmidiateLightningTime_s, "ImmidiateLightningTime");
    getStaticParam(&mCycleY_s, "CycleY");
    getStaticParam(&mDelayTimer_s, "DelayTimer");
    getStaticParam(&mImmidiateLightningXZ_s, "ImmidiateLightningXZ");
    getStaticParam(&mImmidiateLightningY_s, "ImmidiateLightningY");
    getStaticParam(&mAmplitudeY_s, "AmplitudeY");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mCenterPos_d, "CenterPos");
}

}  // namespace uking::ai
