#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/actWeapon.h"

namespace uking::act {
enum class CreateEquipmentSlot : u8;
}

namespace uking::ui {

enum class EquipmentSlot;
enum class PouchItemType;
class PouchItem;

struct WeaponStats {
    int durability{};
    /// Attack power (for offensive weapons) or guard power (for shields).
    int power{};
    act::WeaponModifierInfo modifier{};
    /// Bow modifier value ("add value") or 0 for weapons that are not bows.
    int bow_add_value{};
};

bool isMasterSwordItem(const PouchItem& item);

int getItemHitPointRecover(const sead::SafeString& name);

void getWeaponStats(const PouchItem& item, WeaponStats* stats);
int getBowActorInfoAddValue(const sead::SafeString& name);

int getWeaponInventoryLife(const sead::SafeString& name);
bool isMasterSwordActorName(const sead::SafeString& name);

// TODO: move these to another translation unit (TBD)
// Do not implement until the location is figured out
int getItemGeneralLife(const char* name);

// TODO: move this to yet another translation unit (TBD but not the same one as the above)
void addItemForDebug(const sead::SafeString& name, int value);

void appearFullPouchInfo(const sead::SafeString& item_name);

bool appearNumKorokNuts(bool mode);
bool disappearNumKorokNuts();
bool appearNumDungeonClearSeal(bool mode);
bool disappearNumDungeonClearSeal();
bool appearNumHeroSeal(s32 relic_pattern, bool mode);
bool disappearNumHeroSeal();

void closeShopArmorProcessing();
bool isShopArmorProcessing();
void checkHorseCustomizeEdit();

bool openReadyGoScreen(s32 text_type);
bool isReadyGoScreenAnimFinished();
void minigameScreenMove();
bool openMinigameFinishScreen();
void minigameScreenHideGolfCount();
void closeMiniGameNumTargetsPart();
void minigameScreenHideFlyDistance();
void minigameScreenHideCheckPointNum();
void minigameScreenHideRaceResult();
void appearNumTargets(const sead::SafeString& counter_name);
void setShowCheckPoint(s32 icon_type, const sead::SafeString& counter_name);
void setShowFlyDistance(const sead::SafeString& distance);
void setShowGolfCount(const sead::SafeString& counter_name);
void setShowRaceResult(s32 result_type);

void notifyItemDownloadEndMaybe();
void closeItemMenu();
void startAlbumDownload();
bool isAlbumDownloadDone();
void startPictureBookDownload();
bool isPictureBookDownloadDone();
void startShiekSensorDownload();
void startShiekSensorMoveIconDownload();
bool isAppMapShiekSensorDownloadDone(bool is_move_icon);
void startRemainsMapDownload(bool is_player_close);
bool isRemainsMapDownloadDoneMaybe();
void initPouchForQuest();

int countCookResultsCheck(const sead::SafeString& name, s32 effect_type);
int countCookResultsAllOk(const sead::SafeString& name);

act::CreateEquipmentSlot getCreateEquipmentSlot(ui::PouchItemType type);
ui::EquipmentSlot getEquipmentSlot(act::CreateEquipmentSlot slot);
bool createEquipmentFromItem(const ui::PouchItem* item, const sead::SafeString& caller);

}  // namespace uking::ui
