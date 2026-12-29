#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <thread/seadReadWriteLock.h>
#include "Game/Actor/Damage/actEnemyNoticeLimitMgr.h"
#include "Game/Sound/sndBattleTensionMgr.h"
#include "Game/Sound/sndBossBgmMgr.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Resource/resHandle.h"

namespace uking::act {

// FIXME: incomplete
class DamageInfoMgr {
    SEAD_SINGLETON_DISPOSER(DamageInfoMgr)
    DamageInfoMgr();
    virtual ~DamageInfoMgr();

public:
    class DamageItem {
    public:
        /// The hash of the name of the damage reaction.
        u32 mNameHash;
        /// Flags for every type. See DamageManagerBase::getDamageFromTypeIndex.
        sead::SafeArray<u8, 3> mCanTakeDamageFromType;
    };

    struct ReactionTable {
        /// @return the index of the item or -1
        s32 findItem(const sead::SafeString& name) const;

        ksys::res::Handle res_handle;
        sead::Buffer<DamageItem> items;
    };

    /// Boomerang remote bombs are a scrapped feature.
    static bool enableBoomerangRemoteBombs();
    static int getShieldRideBaseFrame();
    static int getShieldRideHitBaseDamage();
    static f32 getCriticalAttackRatio();

    bool isTrueFormMasterSword() const;

    BattleTensionMgr& getBattleTensionMgr() { return mBattleTensionMgr; }
    BossBgmMgr& getBossBgmMgr() { return mBossBgmMgr; }
    EnemyNoticeLimitMgr& getEnemyNoticeLimitMgr() { return mEnemyNoticeLimitMgr; }
    sead::Buffer<DamageItem>& getDamagesArray() { return mReactionTable.items; }
    const sead::Buffer<DamageItem>& getDamagesArray() const { return mReactionTable.items; }
    const ReactionTable& getReactionTable() const { return mReactionTable; }
    f32 getMasterSwordSearchEvilDist() const { return mMasterSwordSearchEvilDist; }
    bool isMasterSwordDetectedEvil() const { return mMasterSwordDetectedEvil; }
    bool isMasterSwordDisableTrueForm() const { return mMasterSwordDisableTrueForm; }
    void setMasterSwordDisableTrueForm(bool disable) { mMasterSwordDisableTrueForm = disable; }
    bool isOneHitObliteratorActive() const { return mOneHitObliteratorActive; }

private:
    /* 0x0028 */ BattleTensionMgr mBattleTensionMgr;
    /* 0x0450 */ BossBgmMgr mBossBgmMgr;
    /* 0x04f8 */ EnemyNoticeLimitMgr mEnemyNoticeLimitMgr;
    /* 0x05d0 */ ReactionTable mReactionTable;
    /* 0x0630 */ u8 TEMP_630[0xd00 - 0x630];
    /* 0x0d00 */ sead::ReadWriteLock mLock;
    /* 0x0db8 */ u8 TEMP_db8[0x11e4 - 0xdb8];
    /* 0x11e4 */ f32 mMasterSwordSearchEvilDist;
    /* 0x11e8 */ bool mMasterSwordDetectedEvil;
    /* 0x11e9 */ bool mMasterSwordDisableTrueForm;
    /* 0x11ea */ bool mOneHitObliteratorActive;
    /* 0x11f0 */ ksys::act::BaseProcLink _11f0;
    /* 0x1200 */ ksys::act::BaseProcLink _1200;
    /* 0x1210 */ ksys::act::BaseProcLink _1210;
    /* 0x1220 */ ksys::act::BaseProcLink _1230;
    /* 0x1230 */ sead::ReadWriteLock mProcLinkLock;
    /* 0x12e8 */ void* _12e8;
};
KSYS_CHECK_SIZE_NX150(DamageInfoMgr, 0x12F0);

}  // namespace uking::act
