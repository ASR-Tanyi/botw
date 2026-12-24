#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjList.h>
#include <prim/seadEnum.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadCriticalSection.h>

namespace sead {
class Heap;
}

namespace ksys::snd {

// clang-format off
SEAD_ENUM(BgmType,
cEnv,\
cTemperature,\
cHorse,\
cFieldBattle,\
cSilence,\
cSpotBgmMgr,\
cMazeForest,\
cBigMaze,\
cAnimalMaster,\
cBloodyMoon,\
cCastle,\
cGolem,\
cGiant,\
cSandworm,\
cAssassinSenior,\
cDragon,\
cGuardian,\
cGuardianFixed,\
cDungeonBattle,\
cDungeonNormal,\
cDungeonReward,\
cTutorialDungeonBattle,\
cRemainsNormalWind,\
cRemainsNormalElec,\
cRemainsNormalFire,\
cRemainsNormalWater,\
cGanonGrudgeBattle,\
cCurseGanonWind,\
cCurseGanonElec,\
cCurseGanonFire,\
cCurseGanonWater,\
cGanon,\
cGanonBeast,\
cEvent,\
cFinalTrialNormal,\
cFinalTrialPriestBoss,\
cOneHitKillTrial,\
cCurseGanonWindR,\
cCurseGanonElecR,\
cCurseGanonFireR,\
cCurseGanonWaterR,\
cInvalid
)
// clang-format on

SEAD_ENUM(CurseGanonType, Wind, Fire, Elec, Water)

/// Controls when a piece of background music is played.
// TODO: incomplete
class Bgm {
public:
    virtual ~Bgm();

private:
    SEAD_RTTI_BASE(Bgm)
public:
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void setPlayingMaybe(bool playing) { mIsPlayingMaybe = playing; }
    virtual bool m9();
    virtual bool isStoppingMaybe();
    virtual bool m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();

    BgmType getType() const { return mType; }

protected:
    /* 0x08 */ bool mIsPlayingMaybe = false;
    /* 0x0c */ BgmType mType;
};

class PrioritizedBgm : public Bgm {
    SEAD_RTTI_OVERRIDE(PrioritizedBgm, Bgm)
public:
    ~PrioritizedBgm() override;
};

/// A list of reference counted Bgm instances.
// TODO: incomplete
class BgmList {
public:
    BgmList();

    /// Creates the Bgm if necessary and increments its reference count.
    void acquire(BgmType type, sead::Heap* heap);
    void release(BgmType type);
    bool get80() const { return _80; }
    bool get81() const { return _81; }
    /// @return null if the Bgm doesn't exist.
    Bgm* find(BgmType type);

private:
    struct Entry {
        Bgm* bgm;
        s32 ref_count;
    };

    Entry* findEntry(BgmType type);

    /* 0x00 */ sead::ObjList<Entry> mEntries;
    /* 0x30 */ void* _30 = nullptr;
    /* 0x38 */ void* _38 = nullptr;
    /* 0x40 */ sead::CriticalSection mCS;
    /* 0x80 */ bool _80 = false;
    /* 0x81 */ bool _81 = false;
};

}  // namespace ksys::snd
