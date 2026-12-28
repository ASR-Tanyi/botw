#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <prim/seadBitFlag.h>

namespace uking::act {
class PlayerBase;
}

namespace uking {

enum class RuneType : s32 {
    RoundBomb = 0,
    SquareBomb = 1,
    Magnesis = 2,
    Stasis = 3,
    Cryonis = 4,
    Camera = 5,
};

/// Manages the runes of the Sheikah Slate.
// TODO: incomplete
class RuneMgr {
    SEAD_SINGLETON_DISPOSER(RuneMgr)
    RuneMgr();
    virtual ~RuneMgr();

public:
    // 0x000000710067587c
    void requestScopeMaybe();
    // 0x00000071006758b0
    void requestScopeMaybe2();
    // 0x0000007100676214
    bool checkIsSelectedRuneAndCanUse(RuneType rune, act::PlayerBase* player);

    // 0x00000071006754d8
    void removeRemoteBomb(RuneType rune);
    // 0x0000007100675520
    bool isRemoteBombAlive(RuneType rune) const;
    // 0x000000710067622c
    bool isSelectedRune(RuneType rune) const;

    bool isAimingMaybe() const { return _90.isOn(0x10); }
    bool isScopeActiveMaybe() const { return _90.isOn(0x20); }
    bool isAmiiboActiveMaybe() const { return _94.isOn(1); }
    bool isUseTriggeredMaybe() const { return _94.isOn(4); }

private:
    u8 _28[0x90 - 0x28];
    sead::BitFlag32 _90;
    sead::BitFlag32 _94;
};

}  // namespace uking
