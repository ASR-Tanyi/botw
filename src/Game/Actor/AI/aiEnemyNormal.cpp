#include "Game/Actor/AI/aiEnemyNormal.h"
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actAwarenessFilters.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actNPC.h"
#include "Game/Actor/actWeapon.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemy.h"

namespace uking::ai {

/// Ignores the sources on terror layer 0x40.
class TerrorSourceFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSourceBase* source) override;
};

EnemyNormal::NoticeType EnemyNormal::getNoticeType(s32 idx) const {
    static constexpr sead::SafeArray<NoticeType, 9> sNoticeTypes{{
        NoticeType::Player,
        NoticeType::OtherTarget,
        NoticeType::Sound,
        NoticeType::Terror,
        NoticeType::SuspiciousPerson,
        NoticeType::Presence,
        NoticeType::ActiveAlly,
        NoticeType::UnwellAlly,
        NoticeType::Attack,
    }};
    return sNoticeTypes.mBuffer[idx];
}

void EnemyNormal::TargetInfo::set(ksys::act::DetectedAwarenessSource* source) {
    link = &source->source.mActorLink;
    pos = source->_88;
    mtx = source->mtx;
}

void EnemyNormal::TargetInfo::set(ksys::act::BaseProcLink* target) {
    link = target;
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(target, &accessor);
    accessor.getActorMtx().getTranslation(pos);
    mtx = accessor.getActorMtx();
}

inline void EnemyNormal::enableFlag2() {
    if (mStateFlags.isOn(StateFlag::_2))
        return;
    mStateFlags.set(StateFlag::_2);
    if (auto* unk = mActor->get598())
        unk->_14.set(0x2000000);
}

inline void EnemyNormal::disableFlag2() {
    if (!mStateFlags.isOn(StateFlag::_2))
        return;
    mStateFlags.reset(StateFlag::_2);
    if (auto* unk = mActor->get598())
        unk->_14.reset(0x2000000);
}

inline void EnemyNormal::resetEnemyNoticeReceiver() {
    mEnemyNoticeReceiver.reset();
    if (!mAttackerNoticeReceiver.isReceived())
        enableFlag2();
}

inline void EnemyNormal::restartNoActionTimer() {
    mNoActionTimer.reset();
    mIsNoActionTimerEnabled = false;
}

EnemyNormal::EnemyNormal(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyNormal::~EnemyNormal() {
    if (mNoticeInfoMaybe) {
        delete mNoticeInfoMaybe;
        mNoticeInfoMaybe = nullptr;
    }
}

bool EnemyNormal::init_(sead::Heap* heap) {
    mStateFlags.reset(StateFlag::_2);
    mStateFlags.reset(StateFlag::ReducedTerritory);
    mStateFlags.set(StateFlag::_2);
    return true;
}

bool EnemyNormal::allocNoticeInfoMaybe(sead::Heap* heap) {
    mNoticeInfoMaybe = new (heap) NoticeInfoMaybe;
    return mNoticeInfoMaybe != nullptr;
}

void EnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* awareness = mActor->getAwareness()) {
        resetAwarenessRange();
        awareness->enable();
    }

    mTerritoryArea = *mTerritoryArea_m > 0 ? mTerritoryArea_m : mTerritoryArea_s;
    mIgnorePlayerSoundTimer = 0;
    mNoticeDelay = 0;
    changeToInitialState();
    mSpreadTimer = 15;
    mStateFlags.makeAllZero();
    mStateFlags.change(StateFlag::_1,
                       mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_2000000));
    enableFlag2();

    mNoActionTimer.setRange(*mNoActionReactTimeMin_s, *mNoActionReactTimeMax_s);
    restartNoActionTimer();
    mAllyReceiver.reset();
}

bool EnemyNormal::shouldGiveUpMaybe() {
    if (!act::isDamageManagerField54_1_2_5(mActor) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_4) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_1)) {
        return isTargetOutsideTerritory(false);
    }
    return true;
}

bool EnemyNormal::isTargetOutsideTerritory(bool ignore_actor_pos) {
    return isOutsideTerritory(getEnemyTargetPos(mActor), &getEnemyTargetLinkOrEmpty(mActor),
                              ignore_actor_pos);
}

bool EnemyNormal::findInitialAttacker(TargetInfo* info, const NoticeResponse& response) {
    auto* actor = mActor;
    if (!act::isDamageManagerField54_1_2_5(actor) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_4) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_1)) {
        return false;
    }

    if (isOutsideTerritory(act::getPlayerPosition(), &act::getPlayerLink(), false))
        return false;
    if (isTargetOutsideTerritory(false))
        return false;

    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return false;
    auto& attack = enemy->getLastAttackInfo();
    if (mStateFlags.isOn(StateFlag::HasLostTarget) &&
        !ksys::act::isPlayerProfile(&attack.attacker) &&
        !ksys::act::isNotLivingCreature(&attack.attacker)) {
        return false;
    }
    setAttackerTargetInfo(info, &attack);
    return true;
}

// NON_MATCHING: regalloc and the order of the floating point operations
void EnemyNormal::setAttackerTargetInfo(TargetInfo* info, act::LastAttackInfo* attack) const {
    info->mtx = attack->mtx;
    if (attack->is_arrow) {
        const f32 velocity_x = attack->velocity.x;
        const f32 velocity_z = attack->velocity.z;
        sead::Vector3f pos;
        mActor->getMtx().getTranslation(pos);
        if (velocity_x == 0 && velocity_z == 0) {
            sead::Vector3f dir;
            attack->mtx.getBase(dir, 2);
            dir.normalize();
            if (dir.x == 0 && dir.z == 0)
                info->pos.setMul(mActor->getMtx(), sead::Vector3f(0, 0, 20));
            else
                info->pos = pos - dir * 20.0f;
        } else {
            sead::Vector3f velocity = attack->velocity;
            const f32 speed = velocity.normalize();
            info->pos = pos - velocity * sead::Mathf::max(speed * 2.0f, 20.0f);
        }
    } else {
        attack->mtx.getTranslation(info->pos);
    }
    info->link = &attack->attacker;
}

bool EnemyNormal::findInitialTarget(TargetInfo* info, const NoticeResponse& response) {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return false;

    if (enemy->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_2000000) &&
        getCurrentTarget(info, TargetKind::Player, response)) {
        info->flags.set(TargetInfo::Flag::ForceNotice);
        return true;
    }

    if (!act::isDamageManagerField54_1_2_5(mActor) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_4) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_1)) {
        return false;
    }

    if (auto* source = findAwarenessTarget(isInNoticeState(), TargetKind::Player, response.range,
                                           response.flags)) {
        info->set(source);
        info->flags.set(TargetInfo::Flag::ForceNotice);
        return true;
    }

    auto& attacker = enemy->getLastAttackInfo().attacker;
    if (!ksys::act::isPlayerProfile(&attacker) && !ksys::act::isNotLivingCreature(&attacker) &&
        attacker.hasProc()) {
        return false;
    }

    auto* links = getEnemyOrNpcNoticedActorLinks(mActor);
    auto* player = &act::getPlayerLink();
    if (!links || !links->hasLinkWithFlags(*player, 8, false))
        return false;
    info->set(player);
    info->flags.set(TargetInfo::Flag::ForceNotice);
    return true;
}

bool EnemyNormal::getCurrentTarget(TargetInfo* info, TargetKind kind,
                                   const NoticeResponse& response) {
    if (!hasEnemyTarget(mActor))
        return false;
    if (isTargetOutsideTerritory(false))
        return false;

    auto* target = getEnemyTargetLink(mActor);
    if (!isValidTarget(kind, target, response.flags))
        return false;
    info->set(target);
    info->flags.change(TargetInfo::Flag::ForceNotice, response.flags.isOn(4));
    return true;
}

void EnemyNormal::changeToInitialState() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    updateTerritoryReduction();

    TargetInfo info;
    NoticeResponse response;
    response.flags.change(8, enemy->getFlags().isOn(2) || !*mIsMindDoubtTarget_s);

    if (findInitialTarget(&info, response)) {
        setNoticeTarget(NoticeType::Player, info);
        onNoticeTargetSet(NoticeType::Player, info);
        changeToPlayerFound(info);
        if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
            links->removeFlagsFromAll(8);
        return;
    }

    auto* enemy2 = sead::DynamicCast<act::Enemy>(mActor);
    if (enemy2 && enemy2->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_2000000) &&
        getCurrentTarget(&info, TargetKind::NonPlayer, response) &&
        *info.link == enemy2->getLastAttackInfo().attacker) {
        info.flags.set(TargetInfo::Flag::ForceNotice);
        setNoticeTarget(NoticeType::OtherTarget, info);
        onNoticeTargetSet(NoticeType::OtherTarget, info);
        changeToPlayerFound(info);
        return;
    }

    if (*mIsMindDoubtTarget_s && sead::IsDerivedFrom<act::Enemy>(mActor) &&
        getCurrentTarget(&info, TargetKind::SuspiciousPerson, response)) {
        info.flags.set(TargetInfo::Flag::ForceNotice);
        setNoticeTarget(NoticeType::SuspiciousPerson, info);
        onNoticeTargetSet(NoticeType::SuspiciousPerson, info);
        changeToSuspiciousPersonFound(info);
        return;
    }

    if (findInitialAttacker(&info, response)) {
        setNoticeTarget(NoticeType::Attack, info);
        onNoticeTargetSet(NoticeType::Attack, info);
        changeToAttackReaction(info);
        return;
    }

    if (shouldGiveUpMaybe()) {
        NextStateInfo next;
        next.state = NextState::WaitOrGiveUp;
        applyNextState(next);
        changeToGiveUp();
    } else {
        resetTargetAndChangeToWait();
    }
}

void EnemyNormal::updateTerritoryReduction() {
    if (!mStateFlags.isOn(StateFlag::ReducedTerritory))
        return;

    auto* player_info = act::PlayerInfo::instance();
    if (!player_info) {
        mTerritoryAreaOffset = 0;
        mStateFlags.reset(StateFlag::ReducedTerritory);
        return;
    }

    auto* player = &player_info->getPlayerLink();
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    if (!isInTerritory(pos, *player))
        return;
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(player, &accessor);
    sead::Vector3f player_pos;
    accessor.getActorMtx().getTranslation(player_pos);
    if (isInTerritory(player_pos, *player)) {
        mTerritoryAreaOffset = 0;
        mStateFlags.reset(StateFlag::ReducedTerritory);
    }
}

void EnemyNormal::resetTargetAndChangeToWait() {
    resetTarget();
    changeToWait();
}

void EnemyNormal::calc_() {
    auto* child = getCurrentChild();
    updateChildTarget();
    if (isCurrentChild("プレイヤー発見"))
        updateTargetSpread(true);
    else if (isCurrentChild("不審者発見"))
        updateTargetSpread(false);

    updateTimersAndFlags();
    notifyPressBreakObjects();
    if (isGivingUpOrLost())
        notifyNearbyWeapons();

    if (child->isFinished() || child->isFailed()) {
        if (tryNotice(1))
            return;

        if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
            enemy->getFlags().reset(2);
        resetEnemyTarget(mActor);

        NextStateInfo next;
        getNextStateOnChildEnd(&next);
        if (overrideNextState(next)) {
            applyNextState(next);
            return;
        }
        switch (next.state) {
        case NextState::Anger:
            applyNextState(next);
            changeToAnger();
            break;
        case NextState::Lost:
            applyNextState(next);
            changeToLost();
            break;
        case NextState::WaitOrGiveUp:
            applyNextState(next);
            changeToWaitOrGiveUp();
            break;
        default:
            resetTarget();
            changeToWait();
            break;
        }
    } else if (child->isChangeable()) {
        if (tryNotice(0))
            return;

        NextStateInfo next;
        getNextStateOnChildChangeable(&next);
        if (overrideNextState(next)) {
            applyNextState(next);
            return;
        }
        switch (next.state) {
        case NextState::Anger:
            applyNextState(next);
            changeToAnger();
            break;
        case NextState::Lost:
            applyNextState(next);
            changeToLost();
            break;
        case NextState::WaitOrGiveUp:
            applyNextState(next);
            changeToWaitOrGiveUp();
            break;
        default:
            break;
        }
    }
}

void EnemyNormal::updateTimersAndFlags() {
    updateTerritoryReduction();
    if (mNoticeDelay >= 0)
        ksys::Timer::update(&mNoticeDelay, -1);

    if (auto* damage_mgr = mActor->getDamageMgr()) {
        const s32 field54 = damage_mgr->getField54();
        if (mIsNoActionTimerEnabled) {
            mNoActionTimer.update();
        } else {
            bool is_no_action;
            switch (field54) {
            case 1:
            case 2:
            case 5:
                is_no_action = true;
                break;
            default:
                is_no_action = false;
                break;
            }
            if (is_no_action)
                mIsNoActionTimerEnabled = true;
        }
    }

    if (mIgnorePlayerSoundTimer > 0)
        ksys::Timer::update(&mIgnorePlayerSoundTimer, -1);

    if (mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_2000000))
        mStateFlags.set(StateFlag::_1);
    else
        mStateFlags.reset(StateFlag::_1);
}

void EnemyNormal::notifyPressBreakObjects() {
    if (sead::Mathf::equalsEpsilon(mActor->getVelocity().length(), 0))
        return;

    auto* actor = mActor;
    auto* awareness = actor->getAwareness();
    if (!awareness)
        return;

    sead::Vector3f home_pos;
    actor->getHomePos(&home_pos);
    act::PressBreakByEnemyFilter filter;
    ksys::act::ActorLinkConstDataAccess accessor;
    while (auto* source = awareness->getSources().findNext(&filter)) {
        if (source->mDistanceMaybe > *mPressBreakObject_s)
            break;
        ksys::act::acquireActor(&source->source.mActorLink, &accessor);
        actor->sendMessage(*accessor.getMessageTransceiverId(), ksys::MessageType(0x80000be),
                           nullptr, true);
    }
}

void EnemyNormal::notifyNearbyWeapons() {
    auto* actor = mActor;
    auto* chemical = actor->getChemicalStuff();
    if (!chemical || chemical->getC0() == 2 || !chemical->isOnFire())
        return;
    if (*mLostExtinguishFireDist_s <= 0)
        return;
    auto* awareness = actor->getAwareness();
    if (!awareness)
        return;

    sead::Vector3f home_pos;
    actor->getHomePos(&home_pos);
    if (!((home_pos - actor->getMtx().getTranslation()).length() < *mLostExtinguishFireDist_s))
        return;

    act::UnheldWeaponFilter filter;
    ksys::act::ActorLinkConstDataAccess accessor;
    while (auto* source = awareness->getSources().findNext(&filter)) {
        if (source->mDistanceMaybe > *mLostExtinguishFireDist_s)
            break;
        ksys::act::acquireActor(&source->source.mActorLink, &accessor);
        if (!act::Weapon::hasParentActor(accessor)) {
            actor->sendMessage(*accessor.getMessageTransceiverId(), ksys::MessageType(0x800002c),
                               nullptr, true);
        }
    }
}

bool EnemyNormal::tryNotice(s32 mode) {
    TargetInfo info;
    bool noticed = false;
    const s32 num_types = getNumNoticeTypes();
    for (s32 i = 0; i < num_types; ++i) {
        NoticeResponse response;
        if (mode == 1)
            getNoticeResponseOnChildEnd(&response, i);
        else if (mode == 0)
            getNoticeResponse(&response, i);
        if (response.type == NoticeType::None)
            continue;
        if (!findNoticeTarget(&info, response) && !findTarget(&info, response))
            continue;

        const auto type = response.type;
        setNoticeTarget(type, info);
        changeToNoticeState(type, info);
        if (type == NoticeType::Player) {
            if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
                links->removeFlagsFromAll(8);
        }
        noticed = true;
        break;
    }

    if (mNoticeDelay <= 0) {
        mEnemyNoticeReceiver.reset();
        mAllyReceiver.reset();
        mAttackerNoticeReceiver.reset();
    }
    return noticed;
}

void EnemyNormal::leave_() {
    if (auto* awareness = mActor->getAwareness())
        awareness->disable();
    enableFlag2();
    mEnemyNoticeReceiver.reset();
}

void EnemyNormal::getNextStateOnChildEnd(NextStateInfo* next) {
    if (isCurrentChild("プレイヤー発見") || isCurrentChild("不審者発見")) {
        auto* target = getEnemyTargetLink(mActor);
        if (target && target->hasProc() && isLinkedNpcFlagBit2000Set(target))
            next->state = NextState::WaitOrGiveUp;
        else
            next->state = NextState(getCurrentChild()->isFinished());
        next->flags.set(2);
    } else if (isCurrentChild("音気づき")) {
        next->state = NextState::Lost;
    } else if (isCurrentChild("行動中仲間発見")) {
        next->state = NextState::Lost;
    } else if (isCurrentChild("諦め")) {
        next->state = NextState::None;
    } else if (!isWaiting()) {
        next->state = NextState::WaitOrGiveUp;
    }
}

void EnemyNormal::getNextStateOnChildChangeable(NextStateInfo* next) {
    if (isCurrentChild("プレイヤー発見") || isCurrentChild("不審者発見")) {
        if (isTargetOutsideTerritory(true)) {
            auto* target = getEnemyTargetLink(mActor);
            if (target && ksys::act::isPlayerProfile(target))
                next->flags.set(2);
            next->state = NextState::Anger;
        }
    } else if (isCurrentChild("音気づき")) {
        if (*mSoundLostTimer_s >= 0 && mSoundLostTimer.hasEnded())
            next->state = NextState::Lost;
    }
}

void EnemyNormal::applyNextState(const NextStateInfo& next) {
    if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
        links->removeFlagsFromAll(8);

    if (next.flags.isOn(1)) {
        mStateFlags.set(StateFlag::ReducedTerritory);
        const f32 area = *mTerritoryArea;
        const f32 reduction = *mSubsTerritoryArea_s;
        mTerritoryAreaOffset = area > reduction * 2.0f ? -reduction : area * -0.5f;
    }
    if (next.flags.isOn(2))
        resetEnemyNoticeReceiver();
}

void EnemyNormal::resetTarget() {
    if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
        links->removeFlagsFromAll(8);
    resetEnemyTarget(mActor);
}

// NON_MATCHING: the link iterator is passed around by value in the original, which prevents loop
// unrolling
void EnemyNormal::updateTargetSpread(bool a1) {
    if (!mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_2000000))
        return;

    if (!mStateFlags.isOn(StateFlag::_1)) {
        if (auto* target = getEnemyTargetLink(mActor)) {
            mEnemyNoticeSender.setNoticeData(target, mActor, 0, 2, getEnemyTargetPos(mActor), a1);
            notifyNearbyEnemies(true);
        }
    } else if (*mSpeadDist2_s > 0) {
        const s32 state = getEnemyTargetStateMaybe(mActor);
        if (state == 2 || state == 3 || state == 5) {
            ksys::Timer::update(&mSpreadTimer, -1);
            if (mSpreadTimer < 0) {
                auto* target = getEnemyTargetLink(mActor);
                if (target && target->hasProc()) {
                    mSpreadTimer = 10;
                    mEnemyNoticeSender.setNoticeData(target, mActor, 0, 2,
                                                     getEnemyTargetPos(mActor), a1);
                    notifyNearbyEnemies(false);
                }
            }
        }
    }

    auto* links = getEnemyOrNpcNoticedActorLinks(mActor);
    if (!links)
        return;
    for (auto it = links->iterate(0x40); !it.isEnd(); ++it) {
        mEnemyNoticeSender.setNoticeData(&getEnemyTargetLinkOrEmpty(mActor), mActor, 0, 2,
                                         getEnemyTargetPos(mActor), a1);
        mEnemyNoticeSender.sendMessageToProcLink(&*it, true);
    }
}

void EnemyNormal::notifyNearbyEnemies(bool a1) {
    const f32 distance = a1 ? *mSpreadDist_s : *mSpeadDist2_s;
    if (auto* awareness = mActor->getAwareness()) {
        act::EnemySearchTargetFilter filter;
        while (auto* source = awareness->getSources().findNext(&filter)) {
            if (source->mDistanceMaybe < distance) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&source->source.mActorLink, &accessor);
                mEnemyNoticeSender.sendMessage(*accessor.getMessageTransceiverId(), true);
            }
        }
    }

    if (!a1)
        return;
    sead::Vector3f home_pos;
    mActor->getHomePos(&home_pos);
    const auto pos = mActor->getMtx().getTranslation();
    const f32 dx = home_pos.x - pos.x;
    const f32 dz = home_pos.z - pos.z;
    if (sead::Mathf::sqrt(dx * dx + dz * dz) < distance)
        sendMessageToLinkedActorsByTag(mActor, &mEnemyNoticeSender, mFortressTag_s.cstr());
}

void EnemyNormal::notifyFortress(const sead::Vector3f& pos) {
    sead::Vector3f home_pos;
    mActor->getHomePos(&home_pos);
    const auto current_pos = mActor->getMtx().getTranslation();
    const f32 dx = home_pos.x - current_pos.x;
    const f32 dz = home_pos.z - current_pos.z;
    if (sead::Mathf::sqrt(dx * dx + dz * dz) < *mHomePosRadius_s) {
        mNoticePosSender.setPos(pos);
        sendMessageToLinkedActorsByTag(mActor, &mNoticePosSender, mFortressTag_s.cstr());
    }
}

void EnemyNormal::updateChildTarget() {
    auto* child = getCurrentChild();
    if (isCurrentChild("音気づき")) {
        if (updateNoticedSound()) {
            child->setDynamicParam(mNoticedSoundPos, "TargetPos");
            child->setDynamicParam(mNoticedSoundSource, "TargetActor");
            mSoundLostTimer.reset(*mSoundLostTimer_s);
        } else if (!mSoundLostTimer.hasEnded()) {
            mSoundLostTimer.update();
        }
    } else if (isCurrentChild("行動中仲間発見")) {
        if (auto* source = findActiveAlly(&mActiveAlly)) {
            mActiveAlly = source->source.mActorLink;
            mActiveAllyPos = source->_88;
            child->setDynamicParam(mActiveAllyPos, "TargetPos");
            child->setDynamicParam(mActiveAlly, "TargetActor");
        }
    } else if (isCurrentChild("プレイヤー発見") || isCurrentChild("不審者発見")) {
        child->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
    } else if (isCurrentChild("攻撃反応")) {
        if (mAttackReactionTimer > 0)
            ksys::Timer::update(&mAttackReactionTimer, -1);
    }
}

// NON_MATCHING: one swapped instruction
ksys::act::DetectedAwarenessSource* EnemyNormal::findActiveAlly(ksys::act::BaseProcLink* link) {
    act::EnemyFilter enemy_filter(nullptr);
    act::SameActorFilter same_actor_filter(nullptr);
    ksys::act::AwarenessFilter* filter;
    if (link) {
        filter = &same_actor_filter;
        same_actor_filter.setLink(*link);
    } else {
        enemy_filter.setLinks(getEnemyOrNpcNoticedActorLinks2(mActor));
        filter = &enemy_filter;
    }

    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return nullptr;

    if (auto* source = awareness->findNext(ksys::act::AwarenessSensorType::Sight, filter)) {
        if (!isOutsideTerritory(source->_88, &source->source.mActorLink, false))
            return source;
    }

    filter->mIndex = -1;
    auto* sensor = awareness->getSensor(ksys::act::AwarenessSensorType::Hearing);
    if (!sensor)
        return nullptr;
    auto* source = sensor->getSources().findNext(filter);
    if (!source)
        return source;
    if (source->mDistanceMaybe < 5.0f &&
        !isOutsideTerritory(source->_88, &source->source.mActorLink, false)) {
        return source;
    }
    return nullptr;
}

bool EnemyNormal::tryNoticePlayer(bool ignore_territory) {
    auto* actor = mActor;
    sead::BitFlag16 flags;
    auto* source = findAwarenessTarget(ignore_territory, TargetKind::Any, RangeType::Normal, flags);
    if (!source)
        return false;

    auto* link = &source->source.mActorLink;
    setEnemyTarget(actor, *link, &source->mtx, nullptr);

    TargetInfo info;
    info.set(source);
    changeToPlayerFound(info);

    if (actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_2000000)) {
        mStateFlags.set(StateFlag::_1);
        mEnemyNoticeSender.setNoticeData(link, actor, 0, source->_a0, source->_88, false);
        notifyNearbyEnemies(true);
    } else {
        mStateFlags.reset(StateFlag::_1);
    }
    return true;
}

ksys::act::DetectedAwarenessSource* EnemyNormal::findAwarenessTarget(bool ignore_territory,
                                                                     TargetKind kind,
                                                                     RangeType range,
                                                                     const sead::BitFlag16& flags) {
    if (flags.isOn(0x30)) {
        if (kind != TargetKind::NonPlayer)
            return nullptr;
        act::NPCFilter filter;
        filter.setOnlyConfront(flags.isOn(0x20));
        return findAwarenessTargetWithFilter(ignore_territory, &filter, range, flags.isOn(0x40));
    }

    auto* enemy = static_cast<act::Enemy*>(mActor);
    if (isCurrentChild("攻撃反応")) {
        act::PlayerOrWolfLinkTargetFilter filter(enemy);
        return findAwarenessTargetWithFilter(ignore_territory, &filter, range, flags.isOn(0x40));
    }

    act::EnemyRaceTargetFilter filter(enemy);
    u8 filter_flags = 0;
    if (kind == TargetKind::Player || *mSealNoPlayerAwnRequestCount_a >= 1)
        filter_flags |= 2;
    if (kind == TargetKind::NonPlayer)
        filter_flags |= 1;
    filter.getFlags() = filter_flags;
    if (kind != TargetKind::SuspiciousPerson && !flags.isOn(8) && *mIsMindDoubtTarget_s &&
        (!enemy || !enemy->getFlags().isOn(2)))
        filter_flags |= 4;
    filter.getFlags() = filter_flags;
    return findAwarenessTargetWithFilter(ignore_territory, &filter, range, flags.isOn(0x40));
}

void EnemyNormal::changeToPlayerFound(const TargetInfo& info) {
    if (isCurrentChild("プレイヤー発見") && *info.link == getEnemyTargetLinkOrEmpty(mActor))
        return;

    mStateFlags.reset(StateFlag::HasLostTarget);
    if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
        links->removeFlagsFromAll(4);
    mStateFlags.reset(StateFlag::ReducedTerritory);
    mTerritoryAreaOffset = 0;
    restartNoActionTimer();
    mNoticedSoundSource.reset();
    mIgnorePlayerSoundTimer = 0;
    resetAwarenessRange();
    mSpreadTimer = 10;

    ksys::act::ai::InlineParamPack params;
    params.addActor(*info.link, "TargetActor", -1);
    params.addVec3(info.pos, "TargetPos", -1);
    params.addBool(info.flags.isOn(TargetInfo::Flag::ForceNotice), "ForceNotice", -1);
    changeChild("プレイヤー発見", &params);
    if (!mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_2000000))
        notifyFortress(info.pos);
}

inline bool EnemyNormal::isTargetOutOfRange(ksys::act::BaseProcLink* target,
                                            RangeType range) const {
    f32 max_distance;
    switch (range) {
    case RangeType::Close:
        max_distance = *mCloseRangeTerritoryArea_s;
        break;
    case RangeType::Short:
        max_distance = *mShortRangeTerritoryArea_s;
        break;
    default:
        return false;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(target, &accessor);
    const auto target_pos = accessor.getActorMtx().getTranslation();
    const auto pos = mActor->getMtx().getTranslation();
    const f32 dx = target_pos.x - pos.x;
    const f32 dz = target_pos.z - pos.z;
    return !(sead::Mathf::sqrt(dx * dx + dz * dz) < max_distance);
}

ksys::act::DetectedAwarenessSource* EnemyNormal::findAwarenessTargetWithFilter(
    bool ignore_territory, ksys::act::AwarenessFilter* filter, RangeType range, bool any_sensor) {
    auto* actor = mActor;
    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);
    auto* placement_mgr = AutoPlacementMgr::instance();
    if (placement_mgr && placement_mgr->isNonAutoPlacement(pos, true))
        return nullptr;

    auto* awareness = actor->getAwareness();
    if (!awareness)
        return nullptr;

    ksys::act::DetectedAwarenessSource* source;
    if (any_sensor) {
        do {
            source = awareness->getSources().findNext(filter);
            if (!source)
                return nullptr;
        } while (isOutsideTerritory(source->_88, &source->source.mActorLink, false));
    } else {
        if (!awareness->get300())
            return nullptr;
        source = findAwarenessSource(awareness, filter, range);
        if (!source)
            return nullptr;
    }

    auto* link = &source->source.mActorLink;
    if (isTargetOutOfRange(link, range))
        return nullptr;

    sead::Vector3f center_pos;
    getTerritoryCenterPos(&center_pos);
    if (source->_a0 == 0)
        return nullptr;
    if (!ignore_territory && isOutsideTerritory(source->_88, link, false))
        return nullptr;
    return source;
}

ksys::act::DetectedAwarenessSource*
EnemyNormal::findAwarenessSource(ksys::act::AwarenessInstance* awareness,
                                 ksys::act::AwarenessFilter* filter, RangeType range) {
    while (true) {
        auto* source = awareness->findNext(ksys::act::AwarenessSensorType::Sight, filter);
        if (!source)
            return nullptr;
        if (!isOutsideTerritory(source->_88, &source->source.mActorLink, false))
            return source;
    }
}

void EnemyNormal::setNoticeTarget(NoticeType type, const TargetInfo& info) {
    switch (type) {
    case NoticeType::Player:
    case NoticeType::OtherTarget:
        setEnemyTarget(mActor, *info.link, &info.mtx, nullptr);
        break;
    case NoticeType::ActiveAlly:
    case NoticeType::UnwellAlly:
        mActiveAlly = *info.link;
        mActiveAllyPos = info.pos;
        break;
    case NoticeType::Sound:
        mNoticedSoundSource = *info.link;
        mNoticedSoundPos = info.pos;
        break;
    case NoticeType::SuspiciousPerson:
        setEnemyTarget(mActor, *info.link, &info.mtx, nullptr);
        if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
            links->addFlags(*info.link, 8);
        break;
    case NoticeType::Attack:
        if (info.flags.isOn(TargetInfo::Flag::_2)) {
            if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
                enemy->getLastAttackInfo().set(*info.link, info.mtx);
                enemy->getLastAttackInfo()._5c = true;
            }
        }
        break;
    case NoticeType::Terror:
    case NoticeType::Presence:
    default:
        break;
    }
}

void EnemyNormal::changeToWait() {
    mStateFlags.reset(StateFlag::HasLostTarget);
    mStateFlags.reset(StateFlag::ReducedTerritory);
    mTerritoryAreaOffset = 0;
    resetAwarenessRange();
    mNoticedSoundSource.reset();
    mIgnorePlayerSoundTimer = 0;

    ksys::act::ai::InlineParamPack params;
    sead::Vector3f center_pos;
    getTerritoryCenterPos(&center_pos);
    params.addVec3(center_pos, "CentralPos", -1);
    changeChild("待機", &params);
}

void EnemyNormal::changeToGiveUp() {
    if (isCurrentChild("プレイヤー発見"))
        mStateFlags.set(StateFlag::HasLostTarget);
    resetEnemyNoticeReceiver();
    mNoticedSoundSource.reset();
    resetAwarenessRange();
    mIgnorePlayerSoundTimer = 0;

    ksys::act::ai::InlineParamPack params;
    sead::Vector3f pos;
    getTerritoryCenterPos(&pos);
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (enemy && enemy->getFlags().isOn(0x4000000)) {
        if (auto* character = mActor->getNavMeshCharacter()) {
            sead::Vector3f closest_pos;
            if (character->findClosestPos(&closest_pos, pos, 15).isValid())
                pos = closest_pos;
        }
    }
    params.addVec3(pos, "TargetPos", -1);
    changeChild("諦め", &params);
}

void EnemyNormal::changeToLost() {
    if (isCurrentChild("プレイヤー発見"))
        mStateFlags.set(StateFlag::HasLostTarget);
    resetEnemyNoticeReceiver();
    resetAwarenessRange();
    mNoticedSoundSource.reset();
    mIgnorePlayerSoundTimer = 50;
    changeChild("見失い");
}

void EnemyNormal::changeToAnger() {
    mStateFlags.reset(StateFlag::HasLostTarget);
    restartNoActionTimer();
    resetEnemyNoticeReceiver();
    mNoticedSoundSource.reset();
    if (auto* awareness = mActor->getAwareness())
        awareness->setAllSensorScales(1);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("怒り", &params);
}

void EnemyNormal::changeToSuspiciousPersonFound(const TargetInfo& info) {
    mStateFlags.reset(StateFlag::HasLostTarget);
    restartNoActionTimer();
    mNoticedSoundSource.reset();
    mIgnorePlayerSoundTimer = 0;
    resetAwarenessRange();
    mSpreadTimer = 10;

    ksys::act::ai::InlineParamPack params;
    params.addActor(*info.link, "TargetActor", -1);
    params.addVec3(info.pos, "TargetPos", -1);
    params.addBool(info.flags.isOn(TargetInfo::Flag::ForceNotice), "ForceNotice", -1);
    changeChild("不審者発見", &params);
    if (!mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_2000000))
        notifyFortress(info.pos);
}

void EnemyNormal::changeToSoundNoticed(const TargetInfo& info) {
    mStateFlags.reset(StateFlag::HasLostTarget);
    if (!ksys::act::isPlayerProfile(info.link)) {
        if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
            links->addFlags(*info.link, 4);
    }
    restartNoActionTimer();
    mSoundLostTimer.reset(*mSoundLostTimer_s);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(info.pos, "TargetPos", -1);
    params.addActor(*info.link, "TargetActor", -1);
    changeChild("音気づき", &params);
    notifyFortress(info.pos);
}

void EnemyNormal::changeToTerrorNoticed(const TargetInfo& info) {
    mStateFlags.reset(StateFlag::HasLostTarget);
    restartNoActionTimer();

    ksys::act::ai::InlineParamPack params;
    params.addVec3(info.pos, "TargetPos", -1);
    mNoticedSoundSource.reset();
    changeChild("脅威感知", &params);
    notifyFortress(info.pos);
}

void EnemyNormal::changeToPresenceNoticed(const TargetInfo& info) {
    mStateFlags.reset(StateFlag::HasLostTarget);
    restartNoActionTimer();

    ksys::act::ai::InlineParamPack params;
    params.addVec3(info.pos, "TargetPos", -1);
    params.addActor(*info.link, "TargetActor", -1);
    changeChild("気配気づき", &params);
    notifyFortress(info.pos);
}

void EnemyNormal::changeToActiveAllyFound(const TargetInfo& info) {
    mStateFlags.reset(StateFlag::HasLostTarget);
    resetEnemyNoticeReceiver();
    resetAwarenessRange();
    mNoticedSoundSource.reset();

    ksys::act::ai::InlineParamPack params;
    params.addVec3(info.pos, "TargetPos", -1);
    params.addActor(*info.link, "TargetActor", -1);
    changeChild("行動中仲間発見", &params);
    notifyFortress(info.pos);
    if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
        links->addFlags(*info.link, 0x20);
}

void EnemyNormal::changeToUnwellAllyFound(const TargetInfo& info) {
    mStateFlags.reset(StateFlag::HasLostTarget);
    resetEnemyNoticeReceiver();
    resetAwarenessRange();
    mAllyReceiver.reset();
    mNoticedSoundSource.reset();

    ksys::act::ai::InlineParamPack params;
    params.addActor(*info.link, "TargetActor", -1);
    params.addVec3(info.pos, "TargetPos", -1);
    changeChild("不調仲間発見", &params);
    notifyFortress(info.pos);
}

void EnemyNormal::changeToAttackReaction(const TargetInfo& info) {
    mStateFlags.reset(StateFlag::HasLostTarget);
    restartNoActionTimer();
    auto* actor = mActor;
    mIgnorePlayerSoundTimer = 0;
    mNoticedSoundSource.reset();

    ksys::act::ai::InlineParamPack params;
    params.addVec3(info.pos, "TargetPos", -1);
    enlargeAwarenessRange();
    if (auto* awareness = actor->getAwareness()) {
        if (auto* sensor = awareness->getSensor(ksys::act::AwarenessSensorType::Sight)) {
            if (auto* flags = sensor->getFlagsMaybe())
                flags->set(1);
        }
    }
    mAttackReactionTimer = 60;
    changeChild("攻撃反応", &params);
    notifyFortress(info.pos);
}

void EnemyNormal::resetAwarenessRange() {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return;
    awareness->setAllSensorScales(1);
    if (auto* sensor = awareness->getSensor(ksys::act::AwarenessSensorType::Sight)) {
        if (auto* flags = sensor->getFlagsMaybe())
            flags->reset(1);
    }
}

void EnemyNormal::enlargeAwarenessRange() {
    if (auto* awareness = mActor->getAwareness())
        awareness->setAllSensorScales(*mEnlargeAwnRatio_s);
}

bool EnemyNormal::isOutsideTerritory(const sead::Vector3f& pos, ksys::act::BaseProcLink* target,
                                     bool ignore_actor_pos) {
    sead::Vector3f actor_pos;
    mActor->getMtx().getTranslation(actor_pos);
    if (!ignore_actor_pos && !isInTerritory(actor_pos, *target))
        return true;
    if (target->hasProcInCalcState() && !isInTerritory(pos, *target))
        return true;
    return false;
}

bool EnemyNormal::addNoticedSound() {
    TargetInfo info;
    NoticeResponse response;
    response.flags = 0x800;
    if (!findNoticeableSound(&info, response))
        return false;

    info.mtx.getTranslation(mNoticedSoundPos);
    mNoticedSoundSource = *info.link;
    if (!ksys::act::isPlayerProfile(&mNoticedSoundSource)) {
        if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
            links->addFlags(mNoticedSoundSource, 4);
    }
    mEnemyNoticeSender.setNoticeData(info.link, mActor, 1, 1, info.pos, false);
    notifyNearbyEnemies(true);
    return true;
}

bool EnemyNormal::updateNoticedSound() {
    return addNoticedSound();
}

// NON_MATCHING: the address of the actor link payload is computed twice in the original
bool EnemyNormal::handleMessage_(const ksys::Message* message) {
    if (mRequestShareAwarenessReceiver.receive(*message)) {
        if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
            links->addFlags(mRequestShareAwarenessReceiver.mPayload.getData(), 0x40);
        mRequestShareAwarenessReceiver.reset();
        return true;
    }

    if (mEnemyNoticeReceiver.isReceived() || shouldIgnoreNoticeMessagesMaybe())
        return false;

    if (mEnemyNoticeReceiver.receive(*message)) {
        auto& data = mEnemyNoticeReceiver.mPayload.getData();
        sead::Vector3f center_pos;
        getTerritoryCenterPos(&center_pos);
        if (isOutsideTerritory(data.target_pos, &data.target, false)) {
            mEnemyNoticeReceiver.reset();
            return false;
        }
        auto* placement_mgr = AutoPlacementMgr::instance();
        if (placement_mgr && placement_mgr->isNonAutoPlacement(data.target_pos, true))
            return false;
        mAllyReceiver.reset();
        if (!mAttackerNoticeReceiver.isReceived()) {
            mNoticeDelay = sead::GlobalRandom::instance()->getF32Range(8, 20);
            disableFlag2();
        }
        return !data._34.isOn(2);
    }

    if (!mAttackerNoticeReceiver.isReceived() && mAttackerNoticeReceiver.receive(*message)) {
        if (!mEnemyNoticeReceiver.isReceived()) {
            mNoticeDelay = sead::GlobalRandom::instance()->getF32Range(8, 20);
            mAllyReceiver.reset();
            disableFlag2();
        }
        return true;
    }

    if (mActor->getParam()->getRes().mGParamList->getEnemy()->mIsMindFriend.ref() &&
        !mAllyReceiver.isReceived() && mAllyReceiver.receive(*message)) {
        if (!mEnemyNoticeReceiver.isReceived() && !mAttackerNoticeReceiver.isReceived()) {
            mNoticeDelay = sead::GlobalRandom::instance()->getF32Range(18, 40);
            disableFlag2();
        }
        return true;
    }
    return false;
}

bool EnemyNormal::isInTerritory(const sead::Vector3f& pos, ksys::act::BaseProcLink& target) {
    sead::Vector3f center_pos;
    getTerritoryCenterPos(&center_pos);
    const f32 area = getTerritoryArea(&target);
    const bool has_target = target.hasProc();

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&target, &accessor);
    const auto& target_mtx = accessor.getActorMtx();
    const sead::Vector3f target_pos = target_mtx.getTranslation();

    const f32 height = *mTerritoryHeight_s;
    if (height > 0) {
        if (sead::Mathf::abs(center_pos.y - pos.y) > height ||
            sead::Mathf::abs(center_pos.y - target_pos.y) > height) {
            return false;
        }
    }

    const f32 area_sq = area * area;
    const f32 dx = center_pos.x - pos.x;
    const f32 dz = center_pos.z - pos.z;
    if (!(dx * dx + dz * dz < area_sq))
        return false;

    if (has_target) {
        const f32 target_dx = center_pos.x - target_pos.x;
        const f32 target_dz = center_pos.z - target_pos.z;
        if (!(target_dx * target_dx + target_dz * target_dz < area_sq))
            return false;
    }

    auto* placement_mgr = AutoPlacementMgr::instance();
    if (placement_mgr &&
        (placement_mgr->isNonAutoPlacement(mActor->getMtx().getTranslation(), true) ||
         placement_mgr->isNonAutoPlacement(pos, true))) {
        return false;
    }
    return true;
}

f32 EnemyNormal::getTerritoryArea(ksys::act::BaseProcLink* target) const {
    if (!target || !target->hasProc())
        return *mTerritoryArea;
    if (ksys::act::isNPCProfile(target))
        return *mNpcTerritoryArea_s;
    if (ksys::act::isPlayerProfile(target) || ksys::act::isNotLivingCreature(target))
        return *mTerritoryArea + mTerritoryAreaOffset;
    return *mNoPlayerTerritoryArea_s;
}

void EnemyNormal::getTerritoryCenterPos(sead::Vector3f* pos) const {
    mActor->getHomePos(pos);
}

void EnemyNormal::changeToWaitOrGiveUp() {
    sead::Vector3f center_pos;
    getTerritoryCenterPos(&center_pos);
    if ((center_pos - mActor->getMtx().getTranslation()).length() < *mHomePosRadius_s)
        changeToWait();
    else
        changeToGiveUp();
}

// NON_MATCHING: order of the stores to the response
void EnemyNormal::getNoticeResponse(NoticeResponse* response, s32 idx) {
    if (*mSealNoPlayerAwnRequestCount_a >= 1)
        response->flags.set(0x1000);

    const auto type = getNoticeType(idx);
    if (type == NoticeType::SuspiciousPerson) {
        if (!*mIsMindDoubtTarget_s) {
            response->type = NoticeType::None;
            return;
        }
    } else if (type == NoticeType::ActiveAlly || type == NoticeType::UnwellAlly) {
        if (mNoticeDelay > 0) {
            response->type = NoticeType::None;
            return;
        }
    }

    const bool is_target = type == NoticeType::Player || type == NoticeType::OtherTarget;
    if (isCurrentChild("プレイヤー発見")) {
        auto* target = &getEnemyTargetLinkOrEmpty(mActor);
        if (!ksys::act::isPlayerProfile(target)) {
            switch (type) {
            case NoticeType::OtherTarget: {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(target, &accessor);
                if (accessor.hasProc() && act::NPC::isFlagBit2000Set(accessor)) {
                    response->flags.set(0x4f0);
                    response->type = type;
                    response->range = RangeType::Close;
                    return;
                }
                break;
            }
            case NoticeType::Player:
            case NoticeType::Sound:
                response->flags.set(0x684);
                response->type = type;
                response->range = RangeType::Short;
                return;
            default:
                break;
            }
        }
        response->type = NoticeType::None;
        return;
    }

    if (isCurrentChild("不審者発見")) {
        switch (type) {
        case NoticeType::SuspiciousPerson:
        case NoticeType::Presence:
        case NoticeType::ActiveAlly:
        case NoticeType::UnwellAlly:
            response->type = NoticeType::None;
            return;
        default:
            response->flags.set(0x384);
            response->type = type;
            response->range = RangeType::Short;
            return;
        }
    }

    if (isCurrentChild("怒り")) {
        switch (type) {
        case NoticeType::Player:
        case NoticeType::OtherTarget:
        case NoticeType::SuspiciousPerson:
            response->flags.set(3);
            response->type = type;
            return;
        default:
            response->type = NoticeType::None;
            return;
        }
    }

    if (isCurrentChild("見失い")) {
        response->type = type;
        response->flags.set(0x1003);
        return;
    }

    if (isCurrentChild("諦め")) {
        switch (type) {
        case NoticeType::Player:
        case NoticeType::OtherTarget:
        case NoticeType::SuspiciousPerson:
            response->flags.set(1);
            response->type = type;
            return;
        case NoticeType::Sound:
            response->type = NoticeType::None;
            return;
        default:
            response->flags.set(0x1000);
            response->type = type;
            return;
        }
    }

    if (isCurrentChild("音気づき")) {
        if (type == NoticeType::Sound) {
            response->type = NoticeType::None;
            return;
        }
    } else if (isCurrentChild("行動中仲間発見")) {
        if (type == NoticeType::Sound || type == NoticeType::ActiveAlly ||
            type == NoticeType::UnwellAlly) {
            response->type = NoticeType::None;
            return;
        }
    } else if (isCurrentChild("不調仲間発見")) {
        if (type == NoticeType::UnwellAlly || type == NoticeType::Sound) {
            response->type = NoticeType::None;
            return;
        }
    } else if (isCurrentChild("攻撃反応")) {
        switch (type) {
        case NoticeType::Player:
        case NoticeType::OtherTarget:
        case NoticeType::SuspiciousPerson:
            response->flags.set(1);
            response->type = type;
            if (mAttackReactionTimer > 0)
                response->flags.set(8);
            return;
        case NoticeType::Terror:
            response->type = NoticeType::Terror;
            return;
        default:
            response->type = type == NoticeType::Attack ? type : NoticeType::None;
            return;
        }
    } else if (isCurrentChild("脅威感知")) {
        if (!is_target) {
            response->type = NoticeType::None;
            return;
        }
    } else if (isCurrentChild("気配気づき")) {
        if (type == NoticeType::Presence) {
            response->type = NoticeType::None;
            return;
        }
    }

    response->flags.set(1);
    response->type = type;
}

void EnemyNormal::getNoticeResponseOnChildEnd(NoticeResponse* response, s32 idx) {
    const auto type = getNoticeType(idx);
    if (type == NoticeType::SuspiciousPerson) {
        if (!*mIsMindDoubtTarget_s || isCurrentChild("不審者発見")) {
            response->type = NoticeType::None;
            return;
        }
    } else if (type == NoticeType::ActiveAlly || type == NoticeType::UnwellAlly) {
        if (mNoticeDelay > 0) {
            response->type = NoticeType::None;
            return;
        }
    }

    if (isCurrentChild("プレイヤー発見") || isCurrentChild("怒り") || isCurrentChild("見失い") ||
        isCurrentChild("気配気づき") || isCurrentChild("攻撃反応") ||
        isCurrentChild("行動中仲間発見") || isCurrentChild("不調仲間発見") ||
        isCurrentChild("脅威感知")) {
        response->type = NoticeType::None;
        return;
    }

    if (isCurrentChild("音気づき")) {
        switch (type) {
        case NoticeType::Player:
        case NoticeType::OtherTarget:
        case NoticeType::SuspiciousPerson:
            break;
        default:
            response->type = NoticeType::None;
            return;
        }
    }

    response->type = type;
    response->flags.set(1);
}

bool EnemyNormal::isWaiting() const {
    return isCurrentChild("待機");
}

bool EnemyNormal::isGivingUpOrLost() const {
    return isCurrentChild("諦め") || isCurrentChild("見失い");
}

bool EnemyNormal::isInNoticeState() const {
    return isCurrentChild("諦め") || isCurrentChild("音気づき") ||
           isCurrentChild("行動中仲間発見") || isCurrentChild("不調仲間発見") ||
           isCurrentChild("脅威感知");
}

bool EnemyNormal::findTarget(TargetInfo* info, const NoticeResponse& response) {
    switch (response.type) {
    case NoticeType::Player:
        if (findPlayer(info, response))
            return true;
        break;
    case NoticeType::OtherTarget:
        if (findTargetOfKind(info, TargetKind::NonPlayer, response))
            return true;
        break;
    case NoticeType::Sound:
        if (findSound(info, response))
            return true;
        break;
    case NoticeType::Terror:
        if (findTerrorSource(info, response))
            return true;
        break;
    case NoticeType::SuspiciousPerson:
        if (findTargetOfKind(info, TargetKind::SuspiciousPerson, response))
            return true;
        break;
    case NoticeType::Presence:
        if (auto* awareness = mActor->getAwareness()) {
            act::EnemyRaceTargetFilter filter(mActor);
            auto* source = awareness->findNext(ksys::act::AwarenessSensorType::Worry, &filter);
            if (source && !isOutsideTerritory(source->_88, &source->source.mActorLink, false)) {
                info->set(source);
                return true;
            }
        }
        break;
    case NoticeType::ActiveAlly:
        if (auto* source = findActiveAlly(nullptr)) {
            info->set(source);
            return true;
        }
        break;
    case NoticeType::UnwellAlly:
        if (findUnwellAlly(info))
            return true;
        break;
    case NoticeType::Attack:
        if (findAttacker(info))
            return true;
        break;
    default:
        break;
    }
    return false;
}

bool EnemyNormal::findSound(TargetInfo* info, const NoticeResponse& response) {
    if (findNoticeableSound(info, response))
        return true;
    if (mNoticeDelay > 0)
        return false;
    if (!mEnemyNoticeReceiver.isReceived())
        return false;
    auto& data = mEnemyNoticeReceiver.mPayload.getData();
    if (data._20 != 1)
        return false;
    auto* links = getEnemyOrNpcNoticedActorLinks(mActor);
    if (links && links->hasLinkWithFlags(data.target, 4, false))
        return false;

    info->link = &data.target;
    info->pos = data.target_pos;
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&data.target, &accessor);
    info->mtx = accessor.getActorMtx();
    return true;
}

bool EnemyNormal::findUnwellAlly(TargetInfo* info) {
    if (mActor->getParam()->getRes().mGParamList->getEnemy()->mIsMindFriend.ref()) {
        if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor)) {
            auto* link = links->findNearestLink(0x100, mActor->getMtx().getTranslation());
            if (link->hasProcInCalcState()) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(link, &accessor);
                if (accessor.sub_7100D10FB8()) {
                    sead::Vector3f pos;
                    accessor.getActorMtx().getTranslation(pos);
                    if (!isOutsideTerritory(pos, link, false)) {
                        info->set(link);
                        return true;
                    }
                }
            }
        }

        if (auto* awareness = mActor->getAwareness()) {
            act::ActorFlag40Filter filter;
            auto* source = awareness->findNext(ksys::act::AwarenessSensorType::Sight, &filter);
            if (source && !isOutsideTerritory(source->_88, &source->source.mActorLink, false)) {
                info->set(source);
                return true;
            }
        }
    }

    if (!(mNoticeDelay > 0) && mAllyReceiver.isReceived()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mAllyReceiver.mPayload.getData(), &accessor);
        info->link = &mAllyReceiver.mPayload.getData();
        accessor.getActorMtx().getTranslation(info->pos);
        info->mtx = accessor.getActorMtx();
        return true;
    }
    return false;
}

bool EnemyNormal::findAttacker(TargetInfo* info) {
    auto* damage_mgr = static_cast<act::DamageMgr*>(act::getDamageManager(mActor));
    if (damage_mgr && damage_mgr->checkFlag216(2)) {
        if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
            setAttackerTargetInfo(info, &enemy->getLastAttackInfo());
            return true;
        }
    }
    if (mNoActionTimer.value < 0) {
        if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
            setAttackerTargetInfo(info, &enemy->getLastAttackInfo());
            return true;
        }
    }

    if (!(mNoticeDelay > 0) && mAttackerNoticeReceiver.isReceived()) {
        sead::IsDerivedFrom<act::Enemy>(mActor);
        auto& data = mAttackerNoticeReceiver.mPayload.getData();
        info->link = &data._10;
        data._20.getTranslation(info->pos);
        info->mtx = data._20;
        info->flags.set(TargetInfo::Flag::_2);
        return true;
    }
    return false;
}

bool EnemyNormal::isValidTarget(TargetKind kind, ksys::act::BaseProcLink* target,
                                const sead::BitFlag16& flags) const {
    if (!target)
        return false;

    switch (kind) {
    case TargetKind::Player:
        if (!ksys::act::isPlayerProfile(target))
            return false;
        if (flags.isOn(8))
            return true;
        return !act::isActorInEnemyTeamOfLink(mActor, target);
    case TargetKind::SuspiciousPerson:
        return act::isActorInEnemyTeamOfLink(mActor, target);
    case TargetKind::NonPlayer: {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(target, &accessor);
        if (flags.isOn(0x10) && !act::NPC::isConfrontAIMaybe(accessor))
            return false;
        if (flags.isOn(0x20) &&
            (!accessor.isNPCProfile() || act::NPC::isFlagBit2000Set(accessor))) {
            return false;
        }
        return !ksys::act::isPlayerProfile(target);
    }
    default:
        return false;
    }
}

bool EnemyNormal::getNoticedTarget(TargetInfo* info, TargetKind kind,
                                   const NoticeResponse& response) {
    auto& data = mEnemyNoticeReceiver.mPayload.getData();
    if (data._20 != 0 || data._24 != 2 || mNoticeDelay > 0)
        return false;

    switch (kind) {
    case TargetKind::Player:
        if (!ksys::act::isPlayerProfile(&data.target))
            return false;
        if (!data._34.isOn(1) && act::isActorInEnemyTeamOfLink(mActor, &data.target))
            return false;
        break;
    case TargetKind::SuspiciousPerson:
        if (data._34.isOn(1))
            return false;
        if (!act::isActorInEnemyTeamOfLink(mActor, &data.target))
            return false;
        break;
    case TargetKind::NonPlayer:
        if (ksys::act::isPlayerProfile(&data.target))
            return false;
        break;
    default:
        return false;
    }

    info->link = &data.target;
    info->pos = data.target_pos;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&data.target, &accessor);
        info->mtx = accessor.getActorMtx();
    }
    info->flags.change(TargetInfo::Flag::ForceNotice, response.flags.isOn(5));
    return true;
}

// NON_MATCHING: the original uses a conditional select to update the target flags
bool EnemyNormal::findTargetOfKind(TargetInfo* info, TargetKind kind,
                                   const NoticeResponse& response) {
    if (getCurrentTarget(info, kind, response))
        return true;
    if (response.flags.isOn(2))
        return false;

    if (auto* source =
            findAwarenessTarget(isInNoticeState(), kind, response.range, response.flags)) {
        info->set(source);
        info->flags.change(TargetInfo::Flag::ForceNotice, response.flags.isOn(4));
        return true;
    }
    return getNoticedTarget(info, kind, response);
}

bool EnemyNormal::shouldIgnoreNoticeMessagesMaybe() {
    return isCurrentChild("プレイヤー発見") || isCurrentChild("諦め");
}

bool EnemyNormal::findPlayer(TargetInfo* info, const NoticeResponse& response) {
    if (findTargetOfKind(info, TargetKind::Player, response))
        return true;

    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (enemy && enemy->getFlags().isOn(0x8000)) {
        auto* player = &act::getPlayerLink();
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(player, &accessor);
        sead::Vector3f player_pos;
        accessor.getActorMtx().getTranslation(player_pos);
        if (!isOutsideTerritory(player_pos, player, false)) {
            info->set(&act::getPlayerLink());
            info->flags.set(TargetInfo::Flag::ForceNotice);
            return true;
        }
    }

    if (response.flags.isOn(8)) {
        auto* links = getEnemyOrNpcNoticedActorLinks(mActor);
        sead::Vector3f pos;
        mActor->getMtx().getTranslation(pos);
        auto* link = links->findNearestLink(8, pos);
        if (link->hasProcInCalcState() && !isOutsideTerritory(pos, link, false)) {
            info->set(link);
            info->flags.set(TargetInfo::Flag::ForceNotice);
            return true;
        }
    }
    return false;
}

// NON_MATCHING: order of the operands of two orr instructions
bool EnemyNormal::findNoticeableSound(TargetInfo* info, const NoticeResponse& response) {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;

    auto* sensor = awareness->getSensor(ksys::act::AwarenessSensorType::Hearing);
    if (sensor && sensor->getSources().size() != 0) {
        act::EnemyNoiseTargetFilter filter(mActor);
        filter.setTarget(&mNoticedSoundSource);
        u8 player_flag = 0;
        if (*mPlayerSoundSealRefCount_a > 0 || mIgnorePlayerSoundTimer > 0)
            player_flag = 1;
        filter.getFlags() = player_flag;
        filter.getFlags().change(8, response.flags.isOn(0x80));
        filter.getFlags().change(0x20, response.flags.isOn(0x100));
        filter.getFlags().change(4, response.flags.isOn(0x200));
        filter.getFlags().change(0x10, response.flags.isOn(0x400));

        auto* source = awareness->findNext(ksys::act::AwarenessSensorType::Hearing, &filter);
        if (source) {
            auto* target = getEnemyTargetLink(mActor);
            if (!(target && target->hasProc() && *target == source->source.mActorLink) &&
                !isOutsideTerritory(source->_88, &source->source.mActorLink, false) &&
                isValidSoundPos(source->_88)) {
                auto* links = getEnemyOrNpcNoticedActorLinks(mActor);
                const auto is_known = [&] {
                    if (source->source.checkFlag(1))
                        return false;
                    if (!links)
                        return false;
                    if (response.flags.isOn(0x800))
                        return false;
                    return links->hasLinkWithFlags(source->source.mActorLink, 4, false);
                };
                if (!is_known()) {
                    info->set(source);
                    return true;
                }
            }
        }
    }
    return false;
}

bool EnemyNormal::findTerrorSource(TargetInfo* info, const NoticeResponse& response) {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;

    ksys::act::DetectedAwarenessSource* source;
    if (response.flags.isOn(0x1000)) {
        TerrorSourceFilter filter;
        source = awareness->findNext(ksys::act::AwarenessSensorType::Terror, &filter);
    } else {
        auto* sensor = awareness->getSensor(ksys::act::AwarenessSensorType::Terror);
        if (!sensor || sensor->getSources().size() < 1)
            return false;
        source = sensor->getSources().get(0);
    }
    if (source && *mNoticeTerrorLevel_s <= source->_a4) {
        info->set(source);
        return true;
    }
    return false;
}

void EnemyNormal::changeToNoticeState(NoticeType type, const TargetInfo& info) {
    onNoticeTargetSet(type, info);
    switch (type) {
    case NoticeType::Player:
    case NoticeType::OtherTarget:
        changeToPlayerFound(info);
        break;
    case NoticeType::Sound:
        changeToSoundNoticed(info);
        break;
    case NoticeType::Terror:
        changeToTerrorNoticed(info);
        break;
    case NoticeType::SuspiciousPerson:
        changeToSuspiciousPersonFound(info);
        break;
    case NoticeType::Presence:
        changeToPresenceNoticed(info);
        break;
    case NoticeType::ActiveAlly:
        changeToActiveAllyFound(info);
        break;
    case NoticeType::UnwellAlly:
        changeToUnwellAllyFound(info);
        break;
    case NoticeType::Attack:
        changeToAttackReaction(info);
        break;
    default:
        break;
    }
}

void EnemyNormal::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSoundLostTimer_s, "SoundLostTimer");
    getStaticParam(&mNoActionReactTimeMin_s, "NoActionReactTimeMin");
    getStaticParam(&mNoActionReactTimeMax_s, "NoActionReactTimeMax");
    getStaticParam(&mTerritoryArea_s, "TerritoryArea");
    getStaticParam(&mNpcTerritoryArea_s, "NpcTerritoryArea");
    getStaticParam(&mNoPlayerTerritoryArea_s, "NoPlayerTerritoryArea");
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mEnlargeAwnRatio_s, "EnlargeAwnRatio");
    getStaticParam(&mNoticeTerrorLevel_s, "NoticeTerrorLevel");
    getStaticParam(&mSpeadDist2_s, "SpeadDist2");
    getStaticParam(&mHomePosRadius_s, "HomePosRadius");
    getStaticParam(&mSubsTerritoryArea_s, "SubsTerritoryArea");
    getStaticParam(&mLostExtinguishFireDist_s, "LostExtinguishFireDist");
    getStaticParam(&mShortRangeTerritoryArea_s, "ShortRangeTerritoryArea");
    getStaticParam(&mCloseRangeTerritoryArea_s, "CloseRangeTerritoryArea");
    getStaticParam(&mPressBreakObject_s, "PressBreakObject");
    getStaticParam(&mTerritoryHeight_s, "TerritoryHeight");
    getStaticParam(&mIsMindDoubtTarget_s, "IsMindDoubtTarget");
    getStaticParam(&mFortressTag_s, "FortressTag");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
    getAITreeVariable(&mPlayerSoundSealRefCount_a, "PlayerSoundSealRefCount");
    getAITreeVariable(&mSealNoPlayerAwnRequestCount_a, "SealNoPlayerAwnRequestCount");
}

bool TerrorSourceFilter::isMatch(ksys::act::AwarenessSourceBase* source) {
    auto* actor_source = sead::DynamicCast<ksys::act::AwarenessSource>(source);
    return !actor_source || !(actor_source->_3c & 0x40);
}

}  // namespace uking::ai
