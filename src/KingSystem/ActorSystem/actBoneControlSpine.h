#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;

/// Rotates the spine and the neck of an actor. All angles are in radians.
// TODO: incomplete
class BoneControlSpine {
public:
    enum Flag : u16 {
        Flag_BasisSelfPosNeckLR = 1 << 0,
        Flag_BasisSelfPosNeckUD = 1 << 1,
        /// Use the battle limits.
        Flag_Battle = 1 << 4,
        Flag_20 = 1 << 5,
        Flag_OffsetChanged = 1 << 9,
    };

    enum StateFlag : u32 {
        StateFlag_Valid = 1 << 0,
        StateFlag_LookAt = 1 << 1,
        StateFlag_Paused = 1 << 4,
        StateFlag_40 = 1 << 6,
        StateFlag_80 = 1 << 7,
        StateFlag_400 = 1 << 10,
        StateFlag_800 = 1 << 11,
        StateFlag_1000 = 1 << 12,
        StateFlag_2000 = 1 << 13,
    };

    // TODO: incomplete
    struct Node {
        u8 _0[0xec];
        /* 0x0ec */ f32 _ec;
        /* 0x0f0 */ f32 _f0;
        /* 0x0f4 */ f32 default_l_limit;
        /* 0x0f8 */ f32 default_r_limit;
        /* 0x0fc */ f32 default_u_limit;
        /* 0x100 */ f32 default_d_limit;
        /* 0x104 */ f32 l_limit;
        /* 0x108 */ f32 r_limit;
        /* 0x10c */ f32 u_limit;
        /* 0x110 */ f32 d_limit;
        /* 0x114 */ f32 default_l_battle_limit;
        /* 0x118 */ f32 default_r_battle_limit;
        /* 0x11c */ f32 default_u_battle_limit;
        /* 0x120 */ f32 default_d_battle_limit;
        /* 0x124 */ f32 l_battle_limit;
        /* 0x128 */ f32 r_battle_limit;
        /* 0x12c */ f32 u_battle_limit;
        /* 0x130 */ f32 d_battle_limit;
        /* 0x134 */ f32 angle_lr;
        /* 0x138 */ f32 angle_ud;
        /* 0x13c */ f32 default_min_rot;
        /* 0x140 */ f32 default_max_rot;
        /* 0x144 */ f32 min_rot;
        /* 0x148 */ f32 max_rot;
        /* 0x14c */ u8 _14c[0x158 - 0x14c];
        /* 0x158 */ f32 default_l_correct;
        /* 0x15c */ f32 default_r_correct;
        /* 0x160 */ f32 l_correct;
        /* 0x164 */ f32 r_correct;
        /* 0x168 */ f32 default_l_battle_correct;
        /* 0x16c */ f32 default_r_battle_correct;
        /* 0x170 */ f32 l_battle_correct;
        /* 0x174 */ f32 r_battle_correct;
        /* 0x178 */ u8 _178[8];
    };
    KSYS_CHECK_SIZE_NX150(Node, 0x180);

    explicit BoneControlSpine(Actor* actor);

    /// Resets all angles.
    // 0x0000007100d86bd8
    void reset();

    bool isBattleMode() const { return mFlags & Flag_Battle; }
    void setBattleMode() { mFlags |= Flag_Battle; }
    void resetBattleMode() { mFlags &= ~Flag_Battle; }

    void setFlag20() { mFlags |= Flag_20; }
    void resetFlag20() { mFlags &= ~Flag_20; }

    void startLookAt() { mStateFlags |= StateFlag_LookAt; }
    void setStateFlags40And80Maybe(bool clear_40, bool clear_80) {
        if (clear_80)
            mStateFlags &= ~StateFlag_80;
        else
            mStateFlags |= StateFlag_80;
        if (clear_40) {
            mStateFlags &= ~StateFlag_40;
        } else {
            mStateFlags &= ~(StateFlag_400 | StateFlag_800);
            mStateFlags |= StateFlag_40;
        }
    }
    void stopLookAt() { mStateFlags &= ~(StateFlag_LookAt | StateFlag_400 | StateFlag_800); }
    void resetStateFlags40And80() { mStateFlags &= ~(StateFlag_40 | StateFlag_80); }
    void clearTotalAnglesMaybe() { mStateFlags &= ~(StateFlag_1000 | StateFlag_2000); }

    void setNeckPosOffset(const sead::Vector3f& offset) {
        mNeckPosOffset.x = offset.x;
        mNeckPosOffset.y = offset.y;
        mNeckPosOffset.z = offset.z;
    }

    /// Gets the position of the base bone of the neck (with an offset).
    void getNeckBasePos(sead::Vector3f* pos) const;
    /// Same as getNeckBasePos, but relative to the position of the actor.
    void getNeckBaseOffset(sead::Vector3f* offset) const;
    void setLookAtPos(const sead::Vector3f& pos) {
        mLookAtPos.x = pos.x;
        mLookAtPos.y = pos.y;
        mLookAtPos.z = pos.z;
    }
    void getLookAtPos(sead::Vector3f* pos) const;

    void setTotalAngles(const f32& lr, const f32& ud);
    f32 getTotalAngleLR() const;
    f32 getTotalAngleUD() const;
    f32 getAngleUD(const s32& node_idx) const;

    f32 getOffsetAngleLR() const { return mOffsetAngleLR; }
    f32 getOffsetAngleUDMaybe() const;
    /// @param keep_total_angle Whether to rotate the first node to compensate for the change
    void setOffsetAngleLR(const f32& angle, bool keep_total_angle);
    /// @param keep_total_angle Whether to rotate the first node to compensate for the change
    void setOffsetAngleUD(const f32& angle, bool keep_total_angle);

    f32 getTotalLimitL() const;
    f32 getTotalLimitR() const;
    f32 getTotalLimitU() const;
    f32 getTotalLimitD() const;
    f32 getTotalBattleLimitL() const;
    f32 getTotalBattleLimitR() const;
    f32 getTotalBattleLimitU() const;
    f32 getTotalBattleLimitD() const;

    /// These scale the limits of all nodes so that the sum is equal to the specified (positive)
    /// limit.
    void setTotalLimitL(const f32& limit);
    void setTotalLimitR(const f32& limit);
    void setTotalLimitU(const f32& limit);
    void setTotalLimitD(const f32& limit);

    f32 getRotRate() const { return mRotRate; }
    f32 getRetRotRate() const { return mRetRotRate; }
    /// The rate must be between 0 and 1.
    void setRotRate(const f32& rate);
    /// The rate must be between 0 and 1.
    void setRetRotRate(const f32& rate);
    void resetRotRate() { mRotRate = mDefaultRotRate; }
    void resetRetRotRate() { mRetRotRate = mDefaultRetRotRate; }

    /// These change the limits of a single node.
    void setLimitL(const f32& limit, const s32& node_idx);
    void setLimitR(const f32& limit, const s32& node_idx);
    void setLimitU(const f32& limit, const s32& node_idx);
    void setLimitD(const f32& limit, const s32& node_idx);
    void setBattleLimitL(const f32& limit, const s32& node_idx);
    void setBattleLimitR(const f32& limit, const s32& node_idx);
    void setBattleLimitU(const f32& limit, const s32& node_idx);
    void setBattleLimitD(const f32& limit, const s32& node_idx);

    void resetLimitL();
    void resetLimitR();
    void resetLimitU();
    void resetLimitD();
    void resetLimits();
    void resetBattleLimitL();
    void resetBattleLimitR();
    void resetBattleLimitU();
    void resetBattleLimitD();
    void resetBattleLimits();

    void setMinRot(const f32& min);
    void setMaxRot(const f32& max);
    void resetMinRot();
    void resetMaxRot();

private:
    friend class BoneControl;

    /* 0x00 */ Actor* mActor;
    /* 0x08 */ sead::Vector3f mLookAtPos = sead::Vector3f::zero;
    /* 0x18 */ sead::Buffer<Node> mNodes;
    /* 0x28 */ s32 mNumNeckNodes = 0;
    /* 0x30 */ gsys::BoneAccessKeyEx mNeckBaseBoneKey;
    /* 0x68 */ sead::Vector3f _68 = sead::Vector3f::zero;
    /* 0x74 */ sead::Vector3f mNeckPosOffset = sead::Vector3f::zero;
    /* 0x80 */ sead::Vector3f _80 = sead::Vector3f::zero;
    /* 0x8c */ u16 mFlags = 0;
    /* 0x90 */ f32 mOffsetAngleLR = 0;
    /* 0x94 */ f32 mOffsetAngleUD = 0;
    /* 0x98 */ f32 mDefaultRotRate = 0;
    /* 0x9c */ f32 mRotRate = 0;
    /* 0xa0 */ f32 mDefaultRetRotRate = 0;
    /* 0xa4 */ f32 mRetRotRate = 0;
    /* 0xa8 */ f32 mTotalLimitL = 0;
    /* 0xac */ f32 mTotalLimitR = 0;
    /* 0xb0 */ f32 mTotalLimitU = 0;
    /* 0xb4 */ f32 mTotalLimitD = 0;
    /* 0xb8 */ f32 mTotalBattleLimitL = 0;
    /* 0xbc */ f32 mTotalBattleLimitR = 0;
    /* 0xc0 */ f32 mTotalBattleLimitU = 0;
    /* 0xc4 */ f32 mTotalBattleLimitD = 0;
    /* 0xc8 */ f32 mTotalMinRot = 0;
    /* 0xcc */ f32 mTotalMaxRot = 0;
    /* 0xd0 */ f32 mRotSpeedMaybe = 1.0;
    /* 0xd4 */ u32 mStateFlags = 0;
};
KSYS_CHECK_SIZE_NX150(BoneControlSpine, 0xd8);

}  // namespace ksys::act
