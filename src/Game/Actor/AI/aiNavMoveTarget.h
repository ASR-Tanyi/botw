#pragma once

#include <container/seadObjList.h>
#include <math/seadVector.h>
#include "Game/Actor/actRefPosVibrateCheck.h"
#include "Game/Actor/actRefVelRotVibrateCheck.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {
struct NavSearchControl;
}

namespace uking::ai {

class NavMoveTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NavMoveTarget, ksys::act::ai::Ai)
public:
    explicit NavMoveTarget(const InitArg& arg);
    ~NavMoveTarget() override;

    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual const sead::Vector3f& getTargetPos() { return *mTargetPos_d; }
    /// @param pos [out] Optional.
    virtual void updateTargetPos(sead::Vector3f* pos);
    virtual bool isTargetReachable();
    virtual bool isTargetReachableWithRadius();

    void changeToLookAround();
    void changeToGoStraight();
    void changeToMove(const sead::Vector3f& pos);
    void changeToJump();
    void selectMoveChild();
    bool requestPathToTarget();

    bool isOnNavMesh() const;
    bool isTargetNearNavMesh();
    bool isTargetOnNavMesh();
    f32 getDistanceToTarget();
    bool isTargetTooFar() const;
    bool isTargetWithinReach();
    bool canAttackTargetMaybe();

    void resetVibrateCheckers();
    void updateVibrateCheckers();
    bool isVibrating();

    void* _38 = nullptr;
    // aitree_variable at offset 0x40
    void* mRefPosVibrateCheckerForAI_a{};
    // aitree_variable at offset 0x48
    void* mRefVelRotVibrateCheckerforAI_a{};
    sead::FixedObjList<sead::Vector3f, 20> _50;
    void* _300 = nullptr;
    s32 _308 = 0;
    action::SharedRefPosVibrateChecker mRefPosVibrateChecker;
    SharedRefVelRotVibrateChecker mRefVelRotVibrateChecker;
    // static_param at offset 0x320
    const int* mWeaponIdx_s{};
    // static_param at offset 0x328
    const float* mReachTargetArea_s{};
    // static_param at offset 0x330
    const float* mRepathTime_s{};
    // static_param at offset 0x338
    const float* mTooFarDist_s{};
    // static_param at offset 0x340
    const bool* mUseCharacterRadius_s{};
    // static_param at offset 0x348
    const int* mVibrateCheckTime_s{};
    // static_param at offset 0x350
    const int* mRotVibrateCheckTime_s{};
    // static_param at offset 0x358
    const bool* mIsLastLineReachCheck_s{};
    // dynamic_param at offset 0x360
    sead::Vector3f* mTargetPos_d{};
    act::NavSearchControl* mNavSearchControl = nullptr;
    ksys::Timer mRepathTimer{0, 0};
};

}  // namespace uking::ai
