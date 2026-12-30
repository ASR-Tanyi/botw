#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::as {

/// Information about an animation event.
struct ASEventInfo {
    sead::SafeString value;
    /// In frames.
    f32 duration;
    f32 _14;
};
KSYS_CHECK_SIZE_NX150(ASEventInfo, 0x18);

/// Plays the animations of a sequence bank.
// TODO: incomplete
class ASPlayer {
public:
    // These check whether an event is active or has just changed its state.
    // If `check_speed` is true, they return false if the animation is not moving forwards.
    bool checkTriggerEvent(ASEventInfo* info, s32 event_id, bool check_speed) const;
    // 0x000000710116383c
    bool checkHoldEventStart(ASEventInfo* info, s32 event_id, bool check_speed) const;
    bool checkHoldEventEnd(ASEventInfo* info, s32 event_id, bool check_speed) const;
    // 0x00000071011638dc
    bool checkHoldEvent(ASEventInfo* info, s32 event_id, bool check_speed) const;
    bool sub_7101163940() const;
    // 0x0000007101162f2c
    bool sub_7101162F2C() const;
    // 0x0000007101162fe8
    bool sub_7101162FE8() const;
    // 0x00000071011630a4
    f32 sub_71011630A4() const;
    // 0x0000007101163100
    void sub_7101163100(f32 value);
    // 0x00000071011631bc
    void setRateMaybe(f32 rate);
    // 0x000000710116323c
    f32 getFrameCountMaybe() const;
    // 0x0000007101163298
    void setFrameMaybe(f32 frame);
    // 0x00000071011632f8
    f32 getFrameMaybe() const;

    bool has18() const { return _18 != nullptr; }
    bool isFinishedMaybe() const { return mFlags & 1; }

private:
    void* _0;
    void* _8;
    f32 mSpeed;
    void* _18;
    u8 _20[0x40 - 0x20];
    u16 mFlags;
    u8 _48[0x98 - 0x48];
};
KSYS_CHECK_SIZE_NX150(ASPlayer, 0x98);

/// Holds a player for every sequence bank of a target bone.
// TODO: incomplete
struct ASSlot {
    u8 _0[0x20];
    sead::Buffer<ASPlayer> players;
    // 0x00000071011653c4
    bool sub_71011653C4() const;

    u8 _30[0x20];
};
KSYS_CHECK_SIZE_NX150(ASSlot, 0x50);

// TODO: incomplete
class ASList {
public:
    using CheckEventFn = bool (ASPlayer::*)(ASEventInfo* info, s32 event_id,
                                            bool check_speed) const;

    /// Used by actors that do not have any animation.
    static ASList sDummyInstance;

    // 0x000000710115b070
    void startAnimationMaybe(f32 a2, f32 a3, const sead::SafeString& animation, int a5, int a6,
                             bool a7);
    // 0x000000710115c92c
    void sub_710115C92C();
    // 0x000000710115ca28
    void sub_710115CA28();
    // 0x000000710115aa68
    bool hasAnimationMaybe(const sead::SafeString& animation) const;
    bool goLimpFromHeadShotMaybe(u32 a1, const sead::SafeString& a2, u32 a3);  // x_8
    void x_6(f32 value, s32 type, u32 slot);
    s64 x_2(u32 a1, int a2, bool m, u32 a4);
    // 0x000000710115bc28
    s32 sub_710115BC28(const sead::SafeString& animation, f32 a2);
    // 0x000000710115d2d4
    const sead::Vector3f& getAnimDrivenVelocityMaybe();
    // 0x000000710115d3b8
    const sead::Vector3f& getAnimDrivenAngularVelocityMaybe();
    /// Sets the name of the bone that moves the actor.
    // 0x000000710115baf8
    void setTransBone(const sead::SafeString& bone_name);
    // 0x000000710115cd0c
    void resetTransBone();
    // 0x000000710115ce44
    void startAnimDrivenMotionMaybe(const sead::SafeString& bone_name);
    // 0x000000710115d0ac
    void stopAnimDrivenMotionMaybe();
    // 0x000000710115c11c
    bool sub_710115C11C();
    // 0x000000710115c278
    void sub_710115C278(s32 slot);
    // 0x000000710115d4a4
    void sub_710115D4A4(f32 frame, sead::Matrix34f* mtx, bool a3);
    // 0x000000710115f1d8
    void sub_710115F1D8(f32 frame, s32 slot, s32 seq_bank);
    /// Also affects the players that are synchronized with the specified player.
    // 0x000000710115f5c0
    void setFrameMaybe(f32 frame, s32 slot, s32 seq_bank);
    // 0x000000710115ecf4
    const char* getASKeyString(s32 key, bool a2) const;

    /// Returns an empty string if there is no such slot or bank.
    const sead::SafeString& getCurrentASName(s32 slot, s32 seq_bank) const;

    const sead::Buffer<ASSlot>& getSlots() const { return mSlots; }
    bool isAnimDrivenMotionActiveMaybe() const { return mFlags & 2; }
    /// Copies the state of an animation of another actor.
    // 0x000000710115f158
    void syncWithMaybe(ASList* other, s32 slot, s32 other_slot, s32 seq_bank, s32 other_seq_bank);

    s32 getNumSeqBanks(s32 slot) const {
        return slot < mSlots.size() ? mSlots[slot].players.size() : 0;
    }

    /// @return true if there is no such slot or bank.
    bool isFinishedMaybe(s32 slot, s32 seq_bank) const;

    void callPlayer(s32 slot, s32 seq_bank, void (ASPlayer::*fn)());
    void callPlayer(s32 slot, s32 seq_bank, void (ASPlayer::*fn)(f32), f32 value);
    f32 callPlayer(s32 slot, s32 seq_bank, f32 (ASPlayer::*fn)() const) const;
    bool callPlayer(s32 slot, s32 seq_bank, bool (ASPlayer::*fn)() const) const;
    /// @param info [out] Optional
    bool checkEvent(s32 event_id, ASEventInfo* info, s32 slot, s32 seq_bank, CheckEventFn fn,
                    bool check_speed) const;
    /// @param info [out] Optional
    bool checkEventOnAnySlot(s32 event_id, ASEventInfo* info, CheckEventFn fn,
                             bool check_speed) const;

private:
    void* _0;
    u8 _8[0xb8 - 0x8];
    sead::Buffer<ASSlot> mSlots;
    u8 _c8[0x163 - 0xc8];
    u8 mFlags;
};

// 0x000000710115f0b4
s32 getNumSlotsMaybe(const sead::Buffer<ASSlot>& slots);

}  // namespace ksys::as
