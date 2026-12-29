#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actPartsActorList.h"
#include "KingSystem/System/Timer.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
class BaseProcAccessor;
}  // namespace ksys::act

namespace uking::act {

struct NavSearchControl;

// TODO: incomplete
struct EnemyTargetInfo {
    explicit EnemyTargetInfo(ksys::act::Actor* actor);
    ~EnemyTargetInfo();

    /// @param mtx Optional. The matrix of the target is used by default.
    /// @param attention_pos Optional. The previous position of the target is used by default.
    void set(const ksys::act::BaseProcLink& link, const sead::Matrix34f* mtx,
             const sead::Vector3f* attention_pos);

    void reset() {
        link.reset();
        state = 0;
    }

    /* 0x00 */ ksys::act::Actor* actor;
    /* 0x08 */ ksys::act::BaseProcLink link;
    /* 0x18 */ sead::Vector3f pos = sead::Vector3f::zero;
    /* 0x24 */ sead::Matrix34f mtx = sead::Matrix34f::ident;
    /* 0x54 */ sead::Vector3f attention_pos = sead::Vector3f::zero;
    /* 0x60 */ ksys::act::BaseProcLink _60;
    /* 0x70 */ sead::Vector3f notice_pos;
    /* 0x7c */ s32 state = 0;
    /* 0x80 */ u8 _80[0x120 - 0x80];
    /* 0x120 */ sead::BitFlag8 flags;
};
KSYS_CHECK_SIZE_NX150(EnemyTargetInfo, 0x128);

/// Information about the last attack that has hit an enemy.
// TODO: incomplete
struct LastAttackInfo {
    /// The position is moved back by one frame if the attacker is an arrow.
    // 0x00000071006e4478
    void set(ksys::act::BaseProcLink& link, const sead::Matrix34f& attack_mtx);

    /* 0x00 */ ksys::act::BaseProcLink attacker;
    /* 0x10 */ sead::Matrix34f mtx;
    /* 0x40 */ sead::Vector3f velocity;
    /* 0x4c */ sead::Vector3f previous_pos;
    /* 0x58 */ u32 _58;
    /* 0x5c */ bool _5c;
    /* 0x5d */ bool is_arrow;
};
KSYS_CHECK_SIZE_NX150(LastAttackInfo, 0x60);

/// Chooses the time between two attacks. Short, normal and long intervals follow each other
/// randomly.
struct RandomAttackInterval {
    enum class Type : s32 {
        Short = 0,
        Middle = 1,
        Long = 2,
    };

    /// @param intensity The interval is multiplied by this value
    /// @return the number of frames until the next attack
    s32 next(f32 intensity);

    ksys::act::Actor* actor;
    Type type;
};
KSYS_CHECK_SIZE_NX150(RandomAttackInterval, 0x10);

// TODO: incomplete
class Enemy : public CombatActor {
    SEAD_RTTI_OVERRIDE(Enemy, CombatActor)
public:
    s32 getE90() const { return _e90; }
    void setE90(s32 value) { _e90 = value; }

    explicit Enemy(const CreateArg& arg);
    ~Enemy() override;

    s32 getNumArrowsShotMaybe() const { return mNumArrowsShotMaybe; }

    static bool testEnemyFlagsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, s32 flags);
    static bool canEnemyStartBurnMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isEnemyTargetAccMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                      ksys::act::BaseProcAccessor* target);

    ksys::act::PartsActorList* getPartsActorList() override { return &mPartsActorList; }
    ksys::act::PartsActorList& getPartsActors() { return mPartsActorList; }
    bool addPart(const sead::SafeString& key, sead::Heap* heap) {
        return mPartsActorList.addPart(key, heap);
    }
    bool removePart(const sead::SafeString& key) { return mPartsActorList.removePart(key); }
    bool setPartActor(const sead::SafeString& key, ksys::act::Actor* actor) {
        return mPartsActorList.setPartActor(key, actor);
    }
    ksys::act::BaseProcLink& getPartLink(const sead::SafeString& key) const {
        return mPartsActorList.getPartLink(key);
    }

    EnemyTargetInfo& getTargetInfo() { return mTargetInfo; }
    ksys::act::BaseProcLink& getTargetLink() { return mTargetInfo.link; }
    const sead::Vector3f& getTargetPos() const { return mTargetInfo.pos; }
    const sead::Matrix34f& getTargetMtx() const { return mTargetInfo.mtx; }
    const sead::Vector3f& getTargetAttentionPos() const { return mTargetInfo.attention_pos; }
    const sead::Vector3f& getNoticePos() const { return mTargetInfo.notice_pos; }
    s32 getTargetState() const { return mTargetInfo.state; }
    NoticedActorLinks& getNoticedActorLinks() { return mNoticedActorLinks; }
    ksys::act::BaseProcLink& getPlayerLinkMaybe() { return mLastAttackInfo.attacker; }
    LastAttackInfo& getLastAttackInfo() { return mLastAttackInfo; }
    sead::BitFlag32& getFlags() { return mFlags; }
    const sead::BitFlag32& getFlags() const { return mFlags; }

    NavSearchControl* getNavSearchControl() const { return mNavSearchControl; }
    void requestNavSearchControl() { _e82.set(0x40); }

    f32 getAttackIntervalMaybe() const { return mAttackTimer.value; }
    RandomAttackInterval& getAttackInterval() { return mAttackInterval; }
    ksys::Timer& getAttackTimer() { return mAttackTimer; }
    void resetAttackTimer(f32 intensity) { mAttackTimer.reset(mAttackInterval.next(intensity)); }
    f32 getForceTiredLODCountMaybe() const { return mForceTiredLODCountMaybe; }
    void setNoDoubleNoticeTimer(f32 time) { mNoDoubleNoticeTimer = time; }

    // FIXME: figure out the return types and parameters
    virtual void equipCreatedWeaponMaybe();
    virtual void createDamageStatus();
    virtual void createNavCostModifier();
    virtual void modifyDamageReactionInfoMaybe();

protected:
    /* 0x0c38 */ sead::Buffer<ksys::act::BaseProcLink> _c38;
    /* 0x0c48 */ EnemyTargetInfo mTargetInfo;
    /* 0x0d70 */ NoticedActorLinks mNoticedActorLinks;
    /* 0x0e08 */ LastAttackInfo mLastAttackInfo;
    /* 0x0e68 */ ksys::Timer mAttackTimer;
    /* 0x0e74 */ f32 mNoDoubleNoticeTimer;
    /* 0x0e78 */ u8 _e78[0xe82 - 0xe78];
    /* 0x0e82 */ sead::BitFlag16 _e82;
    /* 0x0e84 */ sead::BitFlag32 mFlags;
    /* 0x0e88 */ u8 _e88[0xe90 - 0xe88];
    /* 0x0e90 */ s32 _e90;
    /* 0x0e94 */ u8 _e94[0xf28 - 0xe94];
    /* 0x0f28 */ RandomAttackInterval mAttackInterval;
    /* 0x0f38 */ u8 _f38[0xf4c - 0xf38];
    /* 0x0f4c */ f32 mForceTiredLODCountMaybe = 0;
    /* 0x0f50 */ u8 _f50[0x1128 - 0xf50];
    /* 0x1128 */ ksys::act::PartsActorList mPartsActorList;
    /* 0x1148 */ u8 _1148[0x11a0 - 0x1148];
    /* 0x11a0 */ s32 mNumArrowsShotMaybe;
    /* 0x11a4 */ u8 _11a4[0x12d0 - 0x11a4];
    /* 0x12d0 */ NavSearchControl* mNavSearchControl;
    /* 0x12d8 */ u8 _12d8[0x14c8 - 0x12d8];
};
KSYS_CHECK_SIZE_NX150(Enemy, 0x14c8);

}  // namespace uking::act
