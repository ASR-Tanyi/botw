#include "KingSystem/Sound/sndUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndBgm.h"
#include "KingSystem/Sound/sndBgmGroup.h"
#include "KingSystem/Sound/sndBgmTypes.h"
#include "KingSystem/Sound/sndSoundMgr.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace ksys::snd {

static Bgm* findBgm(BgmType type) {
    auto* group = SoundMgr::instance()->getMusicMgr()->bgm_group;
    return group ? group->findBgm(type) : nullptr;
}

static BgmGroup* tryGetBgmGroup() {
    auto* mgr = getMusicMgr();
    return mgr ? mgr->bgm_group : nullptr;
}

// NON_MATCHING: the original has an extra branch for a null result
MusicMgrMaybe* getMusicMgr() {
    auto* mgr = SoundMgr::instance();
    return mgr ? mgr->getMusicMgr() : nullptr;
}

void* getMusicMgrField8() {
    return SoundMgr::instance()->getMusicMgr()->_8;
}

void* getMusicMgrField10() {
    return SoundMgr::instance()->getMusicMgr()->_10;
}

void* getMusicMgrField18() {
    return SoundMgr::instance()->getMusicMgr()->_18;
}

void* getMusicMgrField78() {
    return SoundMgr::instance()->getMusicMgr()->event_bgm_mgr;
}

BgmGroup* getBgmGroup() {
    auto* mgr = SoundMgr::instance();
    if (!mgr)
        return nullptr;
    auto* music_mgr = mgr->getMusicMgr();
    if (!music_mgr)
        return nullptr;
    return music_mgr->bgm_group;
}

EnvBgmGroup* getEnvBgmGroup() {
    return sead::DynamicCast<EnvBgmGroup>(tryGetBgmGroup());
}

GanonGrudgeBgmGroup* getGanonGrudgeBgmGroup() {
    return sead::DynamicCast<GanonGrudgeBgmGroup>(tryGetBgmGroup());
}

ShrineBgmGroup* getShrineBgmGroup() {
    return sead::DynamicCast<ShrineBgmGroup>(tryGetBgmGroup());
}

TestOfStrengthBgmGroup* getTestOfStrengthBgmGroup() {
    return sead::DynamicCast<TestOfStrengthBgmGroup>(tryGetBgmGroup());
}

TutorialDungeonBgmGroup* getTutorialDungeonBgmGroup() {
    return sead::DynamicCast<TutorialDungeonBgmGroup>(tryGetBgmGroup());
}

BattleBgmGroup* getBattleBgmGroup() {
    return sead::DynamicCast<BattleBgmGroup>(tryGetBgmGroup());
}

FinalTrialBgmGroup* getFinalTrialBgmGroup() {
    return sead::DynamicCast<FinalTrialBgmGroup>(tryGetBgmGroup());
}

EnvBgm* getEnvBgm() {
    return sead::DynamicCast<EnvBgm>(findBgm(BgmType::cEnv));
}

HorseBgm* getHorseBgm() {
    return sead::DynamicCast<HorseBgm>(findBgm(BgmType::cHorse));
}

MazeForestBgm* getMazeForestBgm() {
    return sead::DynamicCast<MazeForestBgm>(findBgm(BgmType::cMazeForest));
}

AssassinSeniorBgm* getAssassinSeniorBgm() {
    return sead::DynamicCast<AssassinSeniorBgm>(findBgm(BgmType::cAssassinSenior));
}

DragonBgm* getDragonBgm() {
    return sead::DynamicCast<DragonBgm>(findBgm(BgmType::cDragon));
}

SpotBgmMgr* getSpotBgmMgr() {
    return sead::DynamicCast<SpotBgmMgr>(findBgm(BgmType::cSpotBgmMgr));
}

GanonBeastBgm* getGanonBeastBgm() {
    return sead::DynamicCast<GanonBeastBgm>(findBgm(BgmType::cGanonBeast));
}

GanonBgm* getGanonBgm() {
    return sead::DynamicCast<GanonBgm>(findBgm(BgmType::cGanon));
}

GanonGrudgeBattleBgm* getGanonGrudgeBattleBgm() {
    return sead::DynamicCast<GanonGrudgeBattleBgm>(findBgm(BgmType::cGanonGrudgeBattle));
}

FinalTrialBossBattleBgm* getFinalTrialBossBattleBgm() {
    return sead::DynamicCast<FinalTrialBossBattleBgm>(findBgm(BgmType::cFinalTrialPriestBoss));
}

CurseGanonBgm* getCurseGanonBgm(const CurseGanonType& type) {
    Bgm* bgm;
    switch (type) {
    case CurseGanonType::Wind:
        bgm = findBgm(BgmType::cCurseGanonWind);
        break;
    case CurseGanonType::Fire:
        bgm = findBgm(BgmType::cCurseGanonFire);
        break;
    case CurseGanonType::Elec:
        bgm = findBgm(BgmType::cCurseGanonElec);
        break;
    case CurseGanonType::Water:
        bgm = findBgm(BgmType::cCurseGanonWater);
        break;
    default:
        return nullptr;
    }
    return sead::DynamicCast<CurseGanonBgm>(bgm);
}

CurseGanonBgm* getCurrentCurseGanonBgm() {
    for (const auto type : CurseGanonType()) {
        if (auto* bgm = getCurseGanonBgm(type))
            return bgm;
    }
    return nullptr;
}

void* getBgmGroupM11() {
    if (auto* group = tryGetBgmGroup())
        return group->m11();
    return nullptr;
}

bool isBgmListField80Set() {
    auto* group = getBgmGroup();
    return group && group->getBgms().get80();
}

bool isBgmListField81Set() {
    auto* group = getBgmGroup();
    return group && group->getBgms().get81();
}

// NON_MATCHING: the invalid handle is copied with a single 16-byte copy
xlink2::HandleSLink searchAndEmitSLink(act::Actor* actor, const char* name, bool force) {
    auto* xlink = actor->getXLink();
    if (xlink && (!xlink->isSoundDisabledMaybe() || force)) {
        if (auto* slink = xlink->getSLink())
            return slink->searchAndEmit(name);
    }
    static xlink2::HandleSLink sInvalidHandle(nullptr, 0);
    return {sInvalidHandle.getEvent(), sInvalidHandle.getCreateId()};
}

void searchAndEmitSLink(act::Actor* actor, const char* name, xlink2::HandleSLink* handle) {
    if (!handle)
        return;
    auto* xlink = actor->getXLink();
    if (!xlink || xlink->isSoundDisabledMaybe())
        return;
    if (auto* slink = xlink->getSLink())
        slink->searchAndEmit(name, handle);
}

}  // namespace ksys::snd
