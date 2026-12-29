#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>

namespace uking::act {

/// The slots of the equipment that the player wears.
enum class ArmorSlot {
    Head = 0,
    Upper = 1,
    Lower = 2,
    Extra0 = 3,
    Extra1 = 4,
    /// The Sheikah Slate.
    Conductor = 5,
};

/// See ArmorEffectNames.
enum class ArmorEffect {
    None = 0,
    ResistHot = 1,
    ResistBurn = 2,
    ResistCold = 3,
    ResistElectric = 4,
    ResistLightning = 5,
    SwimSpeed = 6,
    ClimbSpeed = 7,
    AttackUp = 8,
    Quietness = 9,
    SandMove = 10,
    SnowMove = 11,
    ResistAncient = 12,
    ResistBurnAndResistAncient = 13,
    ResistColdAndResistAncient = 14,
    ResistElectricAndResistAncient = 15,
    SwimSpeedAndResistAncient = 16,
    ResistFreeze = 17,
    WakeWind = 18,
    BeamPowerUp = 19,
    ClimbSpeedHorizontalOnly = 20,
    ResistHotAndWakeWind = 21,
    ClimbSpeedAndBeamPowerUp = 22,
};

/// See ArmorSeriesNames.
enum class ArmorSeries {
    Zora = 0,
    Gerudo = 1,
    GerudoCloth = 2,
    Rito = 3,
    Goron = 4,
    Sheikah = 5,
    Stalfos = 6,
    Ancient = 7,
    Climb = 8,
    Rubber = 9,
    Power = 10,
    Korok = 11,
    AmiiboOcarinaOfTime = 12,
    AmiiboWindWaker = 13,
    AmiiboTwilightPrincess = 14,
    AmiiboSkywardSword = 15,
    AmiiboFirstHero = 16,
    AmiiboMajorasMask = 17,
    Black = 18,
    Tingle = 19,
    Phantom = 20,
    Collaboration = 21,
    PhantomGanon = 22,
    RoyalGuard = 23,
};

extern sead::SafeString ArmorDefaultName;
/// Indexed by ArmorSlot.
extern sead::SafeArray<sead::SafeString, 6> ArmorDefaultNames;
/// Indexed by ArmorEffect.
extern sead::SafeArray<sead::SafeString, 23> ArmorEffectNames;
/// Indexed by ArmorSeries.
extern sead::SafeArray<sead::SafeString, 24> ArmorSeriesNames;

// Names of parameters that are passed to the armor actors when they are created.
extern sead::SafeString ArmorDyeColor;
extern sead::SafeString EnableDynamicColorChange;

}  // namespace uking::act
