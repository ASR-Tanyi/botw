#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Sound/sndBgm.h"

namespace ksys::snd {

// TODO: incomplete
class HorseBgm : public PrioritizedBgm {
    SEAD_RTTI_OVERRIDE(HorseBgm, PrioritizedBgm)
public:
    ~HorseBgm() override;
};

// TODO: incomplete
class MazeForestBgm : public PrioritizedBgm {
    SEAD_RTTI_OVERRIDE(MazeForestBgm, PrioritizedBgm)
public:
    ~MazeForestBgm() override;
};

// TODO: incomplete
class GanonGrudgeBattleBgm : public PrioritizedBgm {
    SEAD_RTTI_OVERRIDE(GanonGrudgeBattleBgm, PrioritizedBgm)
public:
    ~GanonGrudgeBattleBgm() override;
};

// TODO: incomplete
class FinalTrialBossBattleBgm : public PrioritizedBgm {
    SEAD_RTTI_OVERRIDE(FinalTrialBossBattleBgm, PrioritizedBgm)
public:
    ~FinalTrialBossBattleBgm() override;
};

// TODO: incomplete
class EnvBgm : public Bgm {
    SEAD_RTTI_OVERRIDE(EnvBgm, Bgm)
public:
    ~EnvBgm() override;
};

// TODO: incomplete
class DragonBgm : public Bgm {
    SEAD_RTTI_OVERRIDE(DragonBgm, Bgm)
public:
    ~DragonBgm() override;
};

// TODO: incomplete
class SpotBgmMgr : public Bgm {
    SEAD_RTTI_OVERRIDE(SpotBgmMgr, Bgm)
public:
    ~SpotBgmMgr() override;
};

// TODO: incomplete
class AssassinSeniorBgm : public PrioritizedBgm {
    SEAD_RTTI_OVERRIDE(AssassinSeniorBgm, PrioritizedBgm)
public:
    ~AssassinSeniorBgm() override;

    void registerBossMaybe();
    void startMaybe();
    void stopMaybe();
    void stopImmediatelyMaybe();
};

// TODO: incomplete
class GanonBeastBgm : public PrioritizedBgm {
    SEAD_RTTI_OVERRIDE(GanonBeastBgm, PrioritizedBgm)
public:
    ~GanonBeastBgm() override;

    void startMaybe();
    void setLevelMaybe(const s32& level);
    void stop(f32 fade_time);
};

// TODO: incomplete
class GanonBgm : public PrioritizedBgm {
    SEAD_RTTI_OVERRIDE(GanonBgm, PrioritizedBgm)
public:
    ~GanonBgm() override;

    void stop(f32 fade_time);
};

// TODO: incomplete
class CurseGanonBgm : public PrioritizedBgm {
    SEAD_RTTI_OVERRIDE(CurseGanonBgm, PrioritizedBgm)
public:
    ~CurseGanonBgm() override;

    void setLowPassFilterMaybe(f32 value);
    void sub_7101000514();
    void sub_71010007B4();
};

// TODO: incomplete
class SandwormBgm : public PrioritizedBgm {
    SEAD_RTTI_OVERRIDE(SandwormBgm, PrioritizedBgm)
public:
    ~SandwormBgm() override;

    void setEnabledMaybe(bool enabled, u32 actor_id);
};

}  // namespace ksys::snd
