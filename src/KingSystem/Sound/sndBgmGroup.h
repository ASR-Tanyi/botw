#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Sound/sndBgm.h"

namespace ksys::snd {

/// Holds the background music for a type of stage.
// TODO: incomplete
class BgmGroup {
public:
    virtual ~BgmGroup();

private:
    SEAD_RTTI_BASE(BgmGroup)
public:
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void* m11();

    BgmList& getBgms() { return mBgms; }
    const BgmList& getBgms() const { return mBgms; }
    Bgm* findBgm(BgmType type) { return mBgms.find(type); }

private:
    /* 0x08 */ BgmList mBgms;
};

// TODO: incomplete
class EnvBgmGroup : public BgmGroup {
    SEAD_RTTI_OVERRIDE(EnvBgmGroup, BgmGroup)
public:
    ~EnvBgmGroup() override;
};

// TODO: incomplete
class GanonGrudgeBgmGroup : public BgmGroup {
    SEAD_RTTI_OVERRIDE(GanonGrudgeBgmGroup, BgmGroup)
public:
    ~GanonGrudgeBgmGroup() override;
};

// TODO: incomplete
class ShrineBgmGroup : public BgmGroup {
    SEAD_RTTI_OVERRIDE(ShrineBgmGroup, BgmGroup)
public:
    ~ShrineBgmGroup() override;
};

// TODO: incomplete
class TestOfStrengthBgmGroup : public BgmGroup {
    SEAD_RTTI_OVERRIDE(TestOfStrengthBgmGroup, BgmGroup)
public:
    ~TestOfStrengthBgmGroup() override;
};

// TODO: incomplete
class TutorialDungeonBgmGroup : public BgmGroup {
    SEAD_RTTI_OVERRIDE(TutorialDungeonBgmGroup, BgmGroup)
public:
    ~TutorialDungeonBgmGroup() override;
};

// TODO: incomplete
class BattleBgmGroup : public BgmGroup {
    SEAD_RTTI_OVERRIDE(BattleBgmGroup, BgmGroup)
public:
    ~BattleBgmGroup() override;
};

// TODO: incomplete
class FinalTrialBgmGroup : public BgmGroup {
    SEAD_RTTI_OVERRIDE(FinalTrialBgmGroup, BgmGroup)
public:
    ~FinalTrialBgmGroup() override;
};

}  // namespace ksys::snd
