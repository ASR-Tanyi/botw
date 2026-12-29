#pragma once

#include <basis/seadTypes.h>
#include <container/seadRingBuffer.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
}

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

class DamageMgr;

/// Remembers the damage that is dealt to an actor while it is affected by Stasis. It is applied
/// when the effect ends.
class StasisDamageRecords {
public:
    /// See DamageManagerBase.
    struct Record {
        void reset() {
            damage = 0;
            min_damage = 0;
            _8 = 0;
            _c = 0;
            _10 = -1;
            _14 = 15;
            flags.makeAllZero();
            pos = sead::Vector3f::zero;
            damage_dir = sead::Vector3f::ez;
            hit_dir = sead::Vector3f::ez;
            impulse = sead::Vector3f::zero;
        }

        s32 damage;
        s32 min_damage;
        s32 _8;
        s32 _c;
        s32 _10;
        s32 _14;
        sead::BitFlag32 flags;
        /// Relative to the actor.
        sead::Vector3f pos;
        sead::Vector3f damage_dir;
        sead::Vector3f hit_dir;
        sead::Vector3f impulse;
    };
    KSYS_CHECK_SIZE_NX150(Record, 0x4c);

    StasisDamageRecords();

    void reset();
    /// @return how close the stored velocity is to the limit (0.0 - 1.0)
    f32 getBlowPowerRatio(ksys::act::Actor* actor) const;
    f32 getBlowPowerRatio(const ksys::act::ActorLinkConstDataAccess& accessor) const;
    /// @param damage_mgr Optional
    bool push(DamageMgr* damage_mgr, ksys::act::Actor* actor);
    void updateFlashColor(gsys::Model* model, bool start);
    /// Moves the oldest record to the damage manager.
    /// @return whether there are no more records
    bool pop(DamageMgr* damage_mgr);
    void applyImpulse(DamageMgr* damage_mgr);
    /// @param attack_type -1 or the type of the weapon that is used by the player
    void accumulateBlowVelocity(ksys::act::Actor* actor, const sead::Vector3f& velocity,
                                const sead::Vector3f& pos, bool is_attack, bool a5, bool a6,
                                s32 attack_type);
    void resetFlashColor(gsys::Model* model);

    s32 getNumRecords() const { return mRecords.size(); }
    const Record& getLastRecord() const { return mRecords.back(); }
    bool hasBlowVelocity() const { return mHasBlowVelocity; }
    const sead::Vector3f& getBlowVelocity() const { return mBlowVelocity; }

private:
    // TODO: these functions should be in sead::RingBuffer.
    class RecordBuffer : public sead::FixedRingBuffer<Record, 8> {
    public:
        /// Adds an element without initializing it.
        /// @return nullptr if the buffer is full
        Record* emplaceBack() { return mSize < mCapacity ? unsafeGet(mSize++) : nullptr; }
        Record& front() { return mSize < 1 ? mBuffer[0] : *unsafeGet(0); }
    };

    /// @return 1.0 if there is no limit
    f32 getBlowVelocityRatio(f32 mass) const;

    /* 0x000 */ RecordBuffer mRecords;
    /* 0x278 */ u8 mPopTimer = 0;
    /* 0x279 */ u8 mNumAttacks = 0;
    /* 0x27a */ bool mHasBlowVelocity = false;
    /* 0x27b */ bool mIsBlowVelocityChanged = false;
    /* 0x27c */ sead::Vector3f mBlowVelocity{0, 0, 0};
    /* 0x288 */ sead::Vector3f mBlowPos{0, 0, 0};
    /* 0x294 */ f32 mFlashTimer = -1.0f;
};
KSYS_CHECK_SIZE_NX150(StasisDamageRecords, 0x298);

}  // namespace uking::act
