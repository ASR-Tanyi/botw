#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "Game/Actor/actMessageReceiver.h"
#include "Game/Actor/actMessageSender.h"
#include "Game/Actor/actTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/System/Timer.h"

namespace ksys::act {
class AwarenessFilter;
class AwarenessInstance;
struct DetectedAwarenessSource;
}  // namespace ksys::act

namespace uking::act {
struct LastAttackInfo;
}

namespace uking::ai {

class EnemyNormal : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyNormal, ksys::act::ai::Ai)
public:
    explicit EnemyNormal(const InitArg& arg);
    ~EnemyNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    /// Things that can be noticed.
    enum class NoticeType : s32 {
        None = -1,
        Player = 0,
        /// Another actor that is attacked by the enemy.
        OtherTarget = 1,
        Sound = 2,
        Terror = 3,
        SuspiciousPerson = 4,
        Presence = 5,
        ActiveAlly = 6,
        UnwellAlly = 7,
        Attack = 8,
        Explosives = 9,
        FloatingObject = 10,
        Bait = 11,
    };

    /// Specifies which targets are looked for.
    enum class TargetKind : s32 {
        Any = 0,
        Player = 1,
        NonPlayer = 2,
        SuspiciousPerson = 3,
    };

    enum class RangeType : s32 {
        Normal = 0,
        Close = 1,
        Short = 2,
    };

    enum class NextState : s32 {
        None = -1,
        Lost = 0,
        WaitOrGiveUp = 1,
        Anger = 2,
    };

    /// Something that has been noticed.
    struct TargetInfo {
        enum class Flag : u8 {
            ForceNotice = 1,
            _2 = 2,
            NoNotice = 4,
        };

        void set(ksys::act::DetectedAwarenessSource* source);
        void set(ksys::act::BaseProcLink* target);

        ksys::act::BaseProcLink* link = nullptr;
        sead::Matrix34f mtx = sead::Matrix34f::ident;
        sead::Vector3f pos = sead::Vector3f::zero;
        sead::TypedBitFlag<Flag> flags{};
    };
    KSYS_CHECK_SIZE_NX150(TargetInfo, 0x48);

    /// Specifies whether and how something can be noticed.
    struct NoticeResponse {
        NoticeType type = NoticeType::None;
        RangeType range = RangeType::Normal;
        // TODO: figure out the flags
        sead::BitFlag16 flags{};
    };
    KSYS_CHECK_SIZE_NX150(NoticeResponse, 0xc);

    struct NextStateInfo {
        NextState state = NextState::None;
        sead::BitFlag8 flags{};
    };

    struct NoticeInfoMaybe {
        NoticeType type = NoticeType::None;
        TargetInfo target;
        ksys::act::BaseProcLink _50;
        s32 _60 = 0;
    };
    KSYS_CHECK_SIZE_NX150(NoticeInfoMaybe, 0x68);

    enum class StateFlag : u32 {
        _1 = 1,
        _2 = 2,
        ReducedTerritory = 4,
        HasLostTarget = 8,
    };

    /// Tells enemies in the same fortress about the position of a target.
    class NoticePosSender : public act::MessageSender {
    public:
        explicit NoticePosSender(ksys::act::Actor* actor)
            : MessageSender(actor, ksys::MessageType(0x80000c0)) {}
        void* getUserData() override { return &mPayload; }
        void setPos(const sead::Vector3f& pos) { mPayload.set(pos); }

        act::MessagePayload<sead::Vector3f> mPayload;
    };

    class AllyReceiverMaybe : public act::MessageReceiver {
    public:
        ~AllyReceiverMaybe() override { ; }
        bool receive(const ksys::Message& message) override {
            return receiveImpl(message, 0x80000b3, &mPayload);
        }
        void resetPayload() override {}

        act::MessageLinkPayload mPayload;
    };

    class RequestShareAwarenessReceiver : public act::MessageReceiver {
    public:
        ~RequestShareAwarenessReceiver() override { ; }
        bool receive(const ksys::Message& message) override {
            return receiveImpl(message, 0x80000bf, &mPayload);
        }
        void resetPayload() override {}

        act::MessageLinkPayload mPayload;
    };

    virtual void changeToInitialState();
    virtual void resetTargetAndChangeToWait();
    virtual void changeToWaitOrGiveUp();
    virtual void changeToWait();
    virtual void changeToGiveUp();
    virtual void changeToLost();
    virtual void changeToAnger();
    virtual void resetAwarenessRange();
    virtual void enlargeAwarenessRange();
    virtual bool updateNoticedSound();
    virtual bool isValidSoundPos(const sead::Vector3f& pos) const { return true; }
    virtual bool isOutsideTerritory(const sead::Vector3f& pos, ksys::act::BaseProcLink* target,
                                    bool ignore_actor_pos);
    virtual bool isInTerritory(const sead::Vector3f& pos, ksys::act::BaseProcLink& target);
    virtual ksys::act::DetectedAwarenessSource*
    findAwarenessSource(ksys::act::AwarenessInstance* awareness, ksys::act::AwarenessFilter* filter,
                        RangeType range);
    virtual void getTerritoryCenterPos(sead::Vector3f* pos) const;
    /// @param idx Index of the notice type
    virtual void getNoticeResponse(NoticeResponse* response, s32 idx);
    virtual void getNoticeResponseOnChildEnd(NoticeResponse* response, s32 idx);
    virtual bool isInNoticeState() const;
    virtual NoticeType getNoticeType(s32 idx) const;
    virtual s32 getNumNoticeTypes() const { return 9; }
    virtual bool isWaiting() const;
    virtual bool isGivingUpOrLost() const;
    virtual bool findNoticeTarget(TargetInfo* info, const NoticeResponse& response) {
        return false;
    }
    virtual void setNoticeTarget(NoticeType type, const TargetInfo& info);
    virtual void onNoticeTargetSet(NoticeType type, const TargetInfo& info) {}
    virtual void updateChildTarget();
    virtual void getNextStateOnChildEnd(NextStateInfo* next);
    virtual void getNextStateOnChildChangeable(NextStateInfo* next);
    virtual void applyNextState(const NextStateInfo& next);
    /// @return true if the state was changed.
    virtual bool overrideNextState(const NextStateInfo& next) { return false; }
    virtual void resetTarget();
    virtual bool allocNoticeInfoMaybe(sead::Heap* heap);
    virtual bool findNoticeableSound(TargetInfo* info, const NoticeResponse& response);
    virtual bool findPlayer(TargetInfo* info, const NoticeResponse& response);
    virtual bool findTerrorSource(TargetInfo* info, const NoticeResponse& response);
    virtual void changeToAttackReaction(const TargetInfo& info);
    virtual bool shouldGiveUpMaybe();
    virtual bool findInitialAttacker(TargetInfo* info, const NoticeResponse& response);
    virtual bool findInitialTarget(TargetInfo* info, const NoticeResponse& response);
    virtual bool shouldIgnoreNoticeMessagesMaybe();

    bool isTargetOutsideTerritory(bool ignore_actor_pos);
    void setAttackerTargetInfo(TargetInfo* info, act::LastAttackInfo* attack) const;
    bool getCurrentTarget(TargetInfo* info, TargetKind kind, const NoticeResponse& response);
    void updateTerritoryReduction();
    void updateTimersAndFlags();
    void notifyPressBreakObjects();
    void notifyNearbyWeapons();
    bool tryNotice(s32 mode);
    void updateTargetSpread(bool a1);
    void notifyNearbyEnemies(bool a1);
    void notifyFortress(const sead::Vector3f& pos);
    ksys::act::DetectedAwarenessSource* findActiveAlly(ksys::act::BaseProcLink* link);
    bool tryNoticePlayer(bool ignore_territory);
    ksys::act::DetectedAwarenessSource* findAwarenessTarget(bool ignore_territory, TargetKind kind,
                                                            RangeType range,
                                                            const sead::BitFlag16& flags);
    ksys::act::DetectedAwarenessSource*
    findAwarenessTargetWithFilter(bool ignore_territory, ksys::act::AwarenessFilter* filter,
                                  RangeType range, bool any_sensor);
    void changeToPlayerFound(const TargetInfo& info);
    void changeToSuspiciousPersonFound(const TargetInfo& info);
    void changeToSoundNoticed(const TargetInfo& info);
    void changeToTerrorNoticed(const TargetInfo& info);
    void changeToPresenceNoticed(const TargetInfo& info);
    void changeToActiveAllyFound(const TargetInfo& info);
    void changeToUnwellAllyFound(const TargetInfo& info);
    void changeToNoticeState(NoticeType type, const TargetInfo& info);
    bool addNoticedSound();
    f32 getTerritoryArea(ksys::act::BaseProcLink* target) const;
    bool findTarget(TargetInfo* info, const NoticeResponse& response);
    bool findSound(TargetInfo* info, const NoticeResponse& response);
    bool findUnwellAlly(TargetInfo* info);
    bool findAttacker(TargetInfo* info);
    bool isValidTarget(TargetKind kind, ksys::act::BaseProcLink* target,
                       const sead::BitFlag16& flags) const;
    bool getNoticedTarget(TargetInfo* info, TargetKind kind, const NoticeResponse& response);
    bool findTargetOfKind(TargetInfo* info, TargetKind kind, const NoticeResponse& response);

    bool isTargetOutOfRange(ksys::act::BaseProcLink* target, RangeType range) const;
    void enableFlag2();
    void disableFlag2();
    void resetEnemyNoticeReceiver();
    void restartNoActionTimer();

    // aitree_variable at offset 0x38
    int* mPlayerSoundSealRefCount_a{};
    // aitree_variable at offset 0x40
    int* mSealNoPlayerAwnRequestCount_a{};
    NoticeInfoMaybe* mNoticeInfoMaybe = nullptr;
    ksys::act::BaseProcLink mNoticedSoundSource;
    sead::Vector3f mNoticedSoundPos;
    // static_param at offset 0x70
    const int* mWeaponIdx_s{};
    // static_param at offset 0x78
    const int* mSoundLostTimer_s{};
    // static_param at offset 0x80
    const int* mNoActionReactTimeMin_s{};
    // static_param at offset 0x88
    const int* mNoActionReactTimeMax_s{};
    // static_param at offset 0x90
    const float* mTerritoryArea_s{};
    // static_param at offset 0x98
    const float* mNpcTerritoryArea_s{};
    // static_param at offset 0xa0
    const float* mNoPlayerTerritoryArea_s{};
    // static_param at offset 0xa8
    const float* mSpreadDist_s{};
    // static_param at offset 0xb0
    const float* mEnlargeAwnRatio_s{};
    // static_param at offset 0xb8
    const float* mNoticeTerrorLevel_s{};
    // static_param at offset 0xc0
    const float* mSpeadDist2_s{};
    // static_param at offset 0xc8
    const float* mHomePosRadius_s{};
    // static_param at offset 0xd0
    const float* mSubsTerritoryArea_s{};
    // static_param at offset 0xd8
    const float* mLostExtinguishFireDist_s{};
    // static_param at offset 0xe0
    const float* mShortRangeTerritoryArea_s{};
    // static_param at offset 0xe8
    const float* mCloseRangeTerritoryArea_s{};
    // static_param at offset 0xf0
    const float* mPressBreakObject_s{};
    // static_param at offset 0xf8
    const float* mTerritoryHeight_s{};
    // static_param at offset 0x100
    const bool* mIsMindDoubtTarget_s{};
    // static_param at offset 0x108
    sead::SafeString mFortressTag_s{};
    // map_unit_param at offset 0x118
    const float* mTerritoryArea_m{};
    act::RandomTimer mNoActionTimer;
    bool mIsNoActionTimerEnabled = false;
    act::MessageSenderEnemyNotice mEnemyNoticeSender{mActor};
    act::MessageReceiverEnemyNotice mEnemyNoticeReceiver;
    act::MessageReceiverAttackerNotice mAttackerNoticeReceiver;
    AllyReceiverMaybe mAllyReceiver;
    NoticePosSender mNoticePosSender{mActor};
    RequestShareAwarenessReceiver mRequestShareAwarenessReceiver;
    ksys::Timer mSoundLostTimer{0, 0, 0};
    f32 mIgnorePlayerSoundTimer = 0.0f;
    f32 mNoticeDelay = 0.0f;
    f32 mSpreadTimer = 0.0f;
    f32 mAttackReactionTimer = 0.0f;
    u8 _378[0x390 - 0x378];
    ksys::act::BaseProcLink mActiveAlly;
    sead::Vector3f mActiveAllyPos;
    sead::TypedBitFlag<StateFlag> mStateFlags{};
    const float* mTerritoryArea = nullptr;
    f32 mTerritoryAreaOffset = 0.0f;
    ksys::act::BaseProcLink _3c0;
};
KSYS_CHECK_SIZE_NX150(EnemyNormal, 0x3d0);

}  // namespace uking::ai
