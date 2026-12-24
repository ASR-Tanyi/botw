#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/actRefPosVibrateCheck.h"
#include "Game/Actor/actRefVelRotVibrateCheck.h"
#include "Game/Actor/actTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyRangeKeepMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyRangeKeepMove, ksys::act::ai::Ai)
public:
    explicit EnemyRangeKeepMove(const InitArg& arg);
    ~EnemyRangeKeepMove() override;

    bool isChangeable() const override { return getCurrentChild()->isChangeable(); }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual bool isTargetOutOfRange();
    virtual s32 getWeaponIdx() { return *mWeaponIdx_s; }
    virtual void onChangeToBattleStandby() {}
    virtual void onChangeToBattleWalk() {}
    virtual void onChangeToBattleBackAway() {}
    virtual void onChangeToForcedRetreat() { onChangeToBattleBackAway(); }
    virtual void onChangeToSideMove() {}

    void changeToBattleStandby();
    void changeToBattleWalk();
    void changeToBattleBackAway();
    void changeToForcedRetreat();
    /// @param direction 1 or -1
    void changeToSideMove(s8 direction);

    void resetVibrateCheckers();
    void updateVibrateCheckers();
    bool isVibrating();

    /// @return 0 to stay, 1 or -1 to move sideways, or cSideMoveDirRetreat.
    s8 calcSideMoveDirection();
    /// Changes the angle so that the actor moves away from another object.
    /// @param dir Horizontal direction to the target
    void updateSideMoveAngle(f32* angle, f32 weight, const sead::Vector3f& dir, f32 target_distance,
                             const sead::Matrix34f& mtx, bool ignore_distance);

    bool shouldBackAway();
    bool isBackAwayBlocked();
    bool canReachTarget();
    bool isTargetWithinBaseDistance();
    bool isTargetTooClose();
    bool isTargetTooFar();
    bool isBurning() const;

    static constexpr s8 cSideMoveDirRetreat = -5;

    // aitree_variable at offset 0x38
    void* mRefPosVibrateCheckerForAI_a{};
    // aitree_variable at offset 0x40
    void* mRefVelRotVibrateCheckerforAI_a{};
    // static_param at offset 0x48
    const int* mWeaponIdx_s{};
    // static_param at offset 0x50
    const int* mBackTimeMin_s{};
    // static_param at offset 0x58
    const int* mBackTimeMax_s{};
    // static_param at offset 0x60
    const int* mLeaveTimerMin_s{};
    // static_param at offset 0x68
    const int* mLeaveTimerMax_s{};
    // static_param at offset 0x70
    const int* mPosVibrateFrame_s{};
    // static_param at offset 0x78
    const int* mRotVelVibrateFrame_s{};
    // static_param at offset 0x80
    const float* mCloseDist_s{};
    // static_param at offset 0x88
    const float* mFarDist_s{};
    // static_param at offset 0x90
    const float* mOutDist_s{};
    // static_param at offset 0x98
    const float* mBaseDist_s{};
    // static_param at offset 0xa0
    const float* mSpaceDist_s{};
    // static_param at offset 0xa8
    const float* mSpaceAngle_s{};
    // static_param at offset 0xb0
    const bool* mIsCheckBack_s{};
    // static_param at offset 0xb8
    const bool* mIsCheckReachable_s{};
    // static_param at offset 0xc0
    const float* mNoMoveDist_s{};
    act::RandomTimer mBackTimer;
    act::RandomTimer mLeaveTimer;
    act::RandomTimer mStandbyTimer;
    action::SharedRefPosVibrateChecker mRefPosVibrateChecker;
    SharedRefVelRotVibrateChecker mRefVelRotVibrateChecker;
    sead::Vector3f mTargetPos = sead::Vector3f::zero;
    bool mIsWaitingForTargetMove = false;
    bool mIsAvoidingHeatSource = false;
};

}  // namespace uking::ai
