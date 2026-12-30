#pragma once

#include <basis/seadTypes.h>
#include <xlink2/xlink2HandleSLink.h>
#include "KingSystem/Sound/sndBgm.h"

namespace ksys::act {
class Actor;
}

namespace ksys::snd {

class BgmGroup;
class EnvBgmGroup;
class GanonGrudgeBgmGroup;
class ShrineBgmGroup;
class TestOfStrengthBgmGroup;
class TutorialDungeonBgmGroup;
class BattleBgmGroup;
class FinalTrialBgmGroup;

class AssassinSeniorBgm;
class CurseGanonBgm;
class DragonBgm;
class EnvBgm;
class FinalTrialBossBattleBgm;
class GanonBeastBgm;
class GanonBgm;
class GanonGrudgeBattleBgm;
class HorseBgm;
class MazeForestBgm;
class SandwormBgm;
class SpotBgmMgr;
struct MusicMgrMaybe;

/// @return null if the sound system isn't initialized.
MusicMgrMaybe* getMusicMgr();
void* getMusicMgrField8();
void* getMusicMgrField10();
void* getMusicMgrField18();
void* getMusicMgrField78();

// All of these return null if the current stage doesn't use that kind of group or music.

BgmGroup* getBgmGroup();
EnvBgmGroup* getEnvBgmGroup();
GanonGrudgeBgmGroup* getGanonGrudgeBgmGroup();
ShrineBgmGroup* getShrineBgmGroup();
TestOfStrengthBgmGroup* getTestOfStrengthBgmGroup();
TutorialDungeonBgmGroup* getTutorialDungeonBgmGroup();
BattleBgmGroup* getBattleBgmGroup();
FinalTrialBgmGroup* getFinalTrialBgmGroup();
EnvBgm* getEnvBgm();
HorseBgm* getHorseBgm();
MazeForestBgm* getMazeForestBgm();
AssassinSeniorBgm* getAssassinSeniorBgm();
DragonBgm* getDragonBgm();
SpotBgmMgr* getSpotBgmMgr();
GanonBeastBgm* getGanonBeastBgm();
GanonBgm* getGanonBgm();
GanonGrudgeBattleBgm* getGanonGrudgeBattleBgm();
FinalTrialBossBattleBgm* getFinalTrialBossBattleBgm();
SandwormBgm* getSandwormBgm();
CurseGanonBgm* getCurseGanonBgm(const CurseGanonType& type);
/// Gets the first CurseGanonBgm that exists.
CurseGanonBgm* getCurrentCurseGanonBgm();

bool isBgmListField80Set();
bool isBgmListField81Set();

/// @param force  Whether to ignore the sound disabled flag of the actor.
xlink2::HandleSLink searchAndEmitSLink(act::Actor* actor, const char* name, bool force);
void searchAndEmitSLink(act::Actor* actor, const char* name, xlink2::HandleSLink* handle);

// 0x000000710105df50
void emitActorGetDemoSound(const sead::SafeString& actor_name);

}  // namespace ksys::snd
