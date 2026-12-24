#pragma once

#include <math/seadVector.h>
#include <prim/seadTypedBitFlag.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actNavSearchControl.h"
#include "Game/Actor/actTimer.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyBaseFindPlayer : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyBaseFindPlayer, ksys::act::ai::Ai)
public:
    explicit EnemyBaseFindPlayer(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    bool tryStartSurpriseAttack();

    static f32 getEnemyTargetDistance(ksys::act::Actor* actor) {
        const sead::Vector3f pos = actor->getMtx().getTranslation();
        return act::getHorizontalDistance(pos, getEnemyTargetPos(actor));
    }

    bool isTargetInSurpriseAttackRange() {
        return act::isPosInConeAndUnobstructed(
            getEnemyTargetPos(mActor), mActor->getMtx(), *mSurpriseAttackRange_s, *mAttackVMin_s,
            *mAttackVMax_s, sead::Mathf::pi(), sead::Mathf::maxNumber(), 0.8f);
    }

    bool tryForceFirstAttack() {
        if (!(*mForceFirstAttackDist_s < 0.0f) && mFindFlags.isOff(FindFlag::ForceFirstAttack) &&
            isTargetReachable(false) && getEnemyTargetDistance(mActor) < *mForceFirstAttackDist_s) {
            mFindFlags.set(FindFlag::ForceFirstAttack);
            changeToSwiftAttack();
            return true;
        }
        return false;
    }

    void changeToSwiftAttackOrBattle() {
        if (canSwiftAttack())
            changeToSwiftAttack();
        else
            changeToBattle();
    }

    void changeToThreatenOrReturn() {
        if (mFindFlags.isOn(FindFlag::Restraint) && mRestraintTimer.value < 0.0f)
            changeToThreatenReturnChild();
        else
            changeToThreaten();
    }

    enum class FindFlag {
        _1 = 1 << 0,
        /// Whether the target was out of the attack range when the enemy started to threaten.
        _2 = 1 << 1,
        /// Whether the restraint timer has been started.
        Restraint = 1 << 2,
        ForceFirstAttack = 1 << 3,
    };

    virtual f32 getAttackRange();
    virtual bool canAttackTarget();
    virtual bool isTargetReachable(bool use_weapon_range);
    virtual bool isNoticePosReachableMaybe();
    virtual bool isOnImpassableGround();
    virtual bool canReachPos(const sead::Vector3f& pos, bool use_weapon_range);
    virtual void changeToBattle();
    virtual void changeToSwiftAttack();
    virtual bool isTargetStateLost(s32 state);
    virtual bool shouldEnd();
    virtual void updateChildTargetPos();
    virtual bool isThreatening() { return isCurrentChild("威嚇"); }
    virtual bool canThreaten() { return true; }
    virtual void updateLookAtTarget();
    virtual bool tryChangeChildInNotice() { return false; }
    virtual bool tryChangeChildInNoticeFallback() { return false; }
    virtual bool tryChangeChildInSurpriseAttack() { return false; }
    virtual bool tryChangeChildInBattle();
    virtual bool tryChangeChildInThreaten() { return false; }

    void resetLostTimer();
    bool isTargetLost();
    void changeToNoNavMesh();
    void changeToNotice();
    void changeToThreaten();
    void setNoticeTimersAndChangeToNotice();
    bool isLostTimerOver();
    void changeToThreatenReturnChild();
    bool updateThreatenNavGoal();
    bool canSwiftAttack();
    void changeToSurpriseAttackChild();

    /// @return whether the target was clinging to a wall recently.
    static bool updateWallClingTimer(act::SimpleTimer* timer, bool is_clinging) {
        if (is_clinging) {
            timer->value = 15.0f;
            return true;
        }

        timer->update();
        if (timer->value < 0.0f)
            timer->value = 0.0f;
        return !(timer->value <= 0.0f);
    }

    // static_param at offset 0x38
    const int* mSurpriseAttackPer_s{};
    // static_param at offset 0x40
    const int* mWeaponIdx_s{};
    // static_param at offset 0x48
    const int* mLostTimer_s{};
    // static_param at offset 0x50
    const int* mSurpriseAttackTime_s{};
    // static_param at offset 0x58
    const int* mSurpriseAttackTimeRand_s{};
    // static_param at offset 0x60
    const int* mRerouteTimeMin_s{};
    // static_param at offset 0x68
    const int* mRerouteTimeMax_s{};
    // static_param at offset 0x70
    const int* mRestreintTime_s{};
    // static_param at offset 0x78
    const int* mRetTiredFromTime_s{};
    // static_param at offset 0x80
    const float* mSurpriseAttackRange_s{};
    // static_param at offset 0x88
    const float* mAttackRange_s{};
    // static_param at offset 0x90
    const float* mAttackVMin_s{};
    // static_param at offset 0x98
    const float* mAttackVMax_s{};
    // static_param at offset 0xa0
    const float* mSwiftAttackVMin_s{};
    // static_param at offset 0xa8
    const float* mSwiftAttackVMax_s{};
    // static_param at offset 0xb0
    const float* mRestreintTiredDist_s{};
    // static_param at offset 0xb8
    const float* mForceFirstAttackDist_s{};
    // static_param at offset 0xc0
    const float* mRetForceFirstAttackDist_s{};
    // static_param at offset 0xc8
    const float* mPathTooLongDist_s{};
    // static_param at offset 0xd0
    const float* mNoSearchFromTiredDist_s{};
    // aitree_variable at offset 0xd8
    bool* mIsTryingReturnRestreint_a{};
    act::SimpleTimer mSurpriseAttackTimer;
    act::SimpleTimer mThreatenTimer;
    sead::TypedBitFlag<FindFlag> mFindFlags;
    act::NavSearchControl* mNavSearchControl = nullptr;
    act::RandomTimer mRerouteTimer;
    act::RandomActorTimer mLostTimer{mActor};
    act::RandomTimer mThreatenReturnTimer;
    act::SimpleTimer mRestraintTimer;
    sead::Vector3f mLastTargetPos{-100000.0f, 0.0f, 0.0f};
};

}  // namespace uking::ai
