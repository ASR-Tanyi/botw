#pragma once

#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// An angle that is represented as an index (see sead::Mathf::cosIdx).
struct AngleIdx {
    AngleIdx() = default;
    AngleIdx(u32 idx) : idx(idx) {}  // NOLINT(google-explicit-constructor)
    AngleIdx(const AngleIdx&) = default;
    ~AngleIdx() {}
    AngleIdx& operator=(const AngleIdx&) = default;

    u32 idx = 0;
};
KSYS_CHECK_SIZE_NX150(AngleIdx, 4);

// TODO: incomplete. Some of the members belong to PlayerBase.
class Player : public PlayerBase {
    SEAD_RTTI_OVERRIDE(Player, PlayerBase)
public:
    explicit Player(const CreateArg& arg);
    ~Player() override;

    // Animations. A speed of -1.0 means that the default value is used.

    void switchToAnimSequenceMaybe(const char* name, bool x, f32 y);
    void playUpperBodyAS(const char* name, bool x, f32 y);
    void stopUpperBodyAS(bool x);
    void stopUpperBodyASIfActive();
    void stopSlot0Layer1AS(f32 x);
    void stopSlot2AS(f32 x);
    void playFaceAS(const char* name, bool x);
    void updateAttentionMoveAS();
    void updateMoveAS();
    void playTurnAttentionAS();

    /// Updates the character controller from the current state. Most actions call this every frame.
    void actionCommon();
    void applyAnimDrivenVelocityToMove();
    void clearMoveSpeedAndVelocity();
    void setCharCtrlVelocityToTargetPos(const sead::Vector3f& pos);
    f32 getStatusEffectSpeedImpl(bool x);
    void someFloatCalc(const sead::Vector3f* x, f32 y);

    AngleIdx getFacingYawIdx() const;
    void setFacingYawIdx(const AngleIdx& yaw);
    bool setYawMtx(const AngleIdx& yaw, s32 x, s32 y, f32 z);
    void rotateYawTowardsDir();

    bool isSurfingOnGround() const;
    bool isWeaponEquippedImpl();
    bool isShieldEquippedImpl();
    bool isBowEquippedImpl();
    bool isStaminaExhaustedImpl();
    /// Also returns true if a dead player is going to be revived.
    bool stillAliveImpl();
    void decreaseStaminaForActionImpl(f32 amount);

    void putAwayCurrentEquipment(bool x, bool y);
    void drawShield();
    void sheatheShield();
    void updateBowAimChargeShoot(bool x);
    void updateWeaponThrow();

    /// @param pos Optional
    void setLookAtTarget(bool enabled, s32 type, const sead::Vector3f& pos,
                         ksys::act::BaseProcLink* link, const sead::Vector3f& offset);
    void setLookAtObjectEnabled(bool enabled);

    void resetActionFlags() {
        _cec.makeAllZero();
        _cf0.makeAllZero();
        _cf4.makeAllZero();
        _cf8.makeAllZero();
    }
    void stopMoving() {
        mMoveSpeed.value = 0;
        mMoveSpeed.prev_value = 0;
    }

    // TODO: figure out what the members are and make them private.
    /* 0x0c34 */ u8 _c34[0xc40 - 0xc34];
    /* 0x0c40 */ sead::BitFlag32 _c40;
    /* 0x0c44 */ sead::BitFlag32 _c44;
    /* 0x0c48 */ sead::BitFlag32 _c48;
    /* 0x0c4c */ sead::BitFlag32 _c4c;
    /* 0x0c50 */ sead::BitFlag64 _c50;
    /* 0x0c58 */ u8 _c58[0xce8 - 0xc58];
    /* 0x0ce8 */ s32 _ce8;
    /* 0x0cec */ sead::BitFlag32 _cec;
    /* 0x0cf0 */ sead::BitFlag32 _cf0;
    /* 0x0cf4 */ sead::BitFlag32 _cf4;
    /* 0x0cf8 */ sead::BitFlag32 _cf8;
    /* 0x0cfc */ u8 _cfc[0x14c0 - 0xcfc];
    /* 0x14c0 */ bool _14c0;
    /* 0x14c1 */ u8 _14c1[0x1770 - 0x14c1];
    /* 0x1770 */ sead::Vector3f mPos;
    /* 0x177c */ u8 _177c[0x17f0 - 0x177c];
    /* 0x17f0 */ bool _17f0;
    /* 0x17f1 */ bool _17f1;
    /* 0x17f2 */ bool _17f2;
    /* 0x17f4 */ s32 _17f4;
    /* 0x17f8 */ s32 _17f8;
    /* 0x17fc */ s32 _17fc;
    // These are used for different things by every action.
    /* 0x1800 */ f32 _1800;
    /* 0x1804 */ f32 _1804;
    /* 0x1808 */ f32 _1808;
    /* 0x180c */ f32 _180c;
    /* 0x1810 */ f32 _1810;
    /* 0x1814 */ f32 _1814;
    /* 0x1818 */ f32 _1818;
    /* 0x181c */ sead::Vector3f _181c;
    /* 0x1828 */ sead::Vector3f _1828;
    /* 0x1834 */ s32 _1834;
    /* 0x1838 */ u8 _1838[0x1844 - 0x1838];
    /* 0x1844 */ ksys::Timer _1844;
    /* 0x1850 */ ksys::Timer _1850;
    /* 0x185c */ u8 _185c[0x1c68 - 0x185c];
    /* 0x1c68 */ u32 _1c68;
    /* 0x1c6c */ u8 _1c6c[0x1cb0 - 0x1c6c];
    /* 0x1cb0 */ s32 _1cb0;
    /* 0x1cb4 */ u8 _1cb4[0x1cd4 - 0x1cb4];
    /* 0x1cd4 */ s32 _1cd4;
    /* 0x1cd8 */ s32 _1cd8;
    /* 0x1cdc */ u8 _1cdc[0x1d70 - 0x1cdc];
    /* 0x1d70 */ ksys::Timer _1d70;
    /* 0x1d7c */ u8 _1d7c[0x1de8 - 0x1d7c];
    /* 0x1de8 */ ksys::Timer _1de8;
    /* 0x1df4 */ u8 _1df4[0x1e90 - 0x1df4];
    /* 0x1e90 */ ksys::Timer _1e90;
    /* 0x1e9c */ u8 _1e9c[0x1ec0 - 0x1e9c];
    /* 0x1ec0 */ ksys::Timer _1ec0;
    /* 0x1ecc */ u8 _1ecc[0x20bc - 0x1ecc];
    /* 0x20bc */ ksys::VFRValue mMoveSpeed;
};

}  // namespace uking::act

namespace uking::event {

/// Starts the game over event.
void callPlayerGameOverDemo(ksys::act::Actor* player);

}  // namespace uking::event
