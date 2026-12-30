#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/actWeapon.h"

namespace eui {
class CapturePane;
class LayoutEx;
}  // namespace eui

namespace uking::act {
enum class CreateEquipmentSlot : u8;
}

namespace uking::act {
class NpcShopData;
class PlayerBase;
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

// 0x0000007100986160
eui::CapturePane* findCapturePane(eui::LayoutEx* layout, const char* name);
// 0x0000007100a96490
void openPickUpScreen(ksys::act::Actor* actor);
/// @param ui_index Index in the list of runes and apps of the Sheikah Slate (0: Magnesis).
/// @param player Unused
// 0x0000007100a9bd38
bool isSelectedRuneEqualToItemType(s32 ui_index, act::PlayerBase* player = nullptr);
// 0x0000007100a95924
void showInfoOverlayWithString(s32 idx, const sead::SafeString& string);
// 0x0000007100a9530c
int getPorchNum(const sead::SafeString& name);
// 0x0000007100a991c0
bool isShortcutMenuStateActive();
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

bool isHeartGaugeDemoPlaying();
// 0x0000007100a94e08
bool isMainScreen3DGaugeUpDemoPlaying();
void startHeartGaugeLifeUpDemo();
void setHeartGaugeDisplayed(bool displayed);
void setDispHeartGauge(bool displayed, bool displayed_ex, bool is_get_demo);
void startMainScreen3DLifeUpDemoMaybe();
void setStaminaGaugeDisplayFlag(bool displayed);
void setStaminaGaugeDisplayExFlag(bool displayed);

void setShopFixedItemNum(bool select_all);
void npcBuyItemImpl();
void npcSellItemImpl();
void npcManufactItem(const sead::SafeString& name);
bool isDyeShopSelectMaterialOpen();
void closeDyeShopSelectMaterial();
bool isShopHorseScreenOpen();
bool openShopHorseReception();
bool openShopHorseReceptionRelease();
bool openShopHorseReceptionResurrect();
void openShopHorseInfoOnHorse();
void openShopHorseInfoOnNamedHorse();
void closeShopHorseScreen();
void closeHorseCustomShop();
bool isHorseCustomShopOpen();

void resumeShopScreen();
bool isShopSaleOpen();
bool isShopSaleCollectedItemOpen();
void openShopSale(act::NpcShopData* shop_data, bool is_purchase);
void openShopSaleCollectedItem(act::NpcShopData* shop_data);
void openShopSalePicture(act::NpcShopData* shop_data);
bool isShopMakeArtifactOpen();
void openShopMakeArtifact(act::NpcShopData* shop_data);
bool isShopPurchaseEnemyMaterialOpen();
void openShopPurchaseEnemyMaterial();
bool isDyeShopOpen();
void openDyeShopSelectMaterial();
void resumeDyeShopSelectMaterialMaybe();

void openMapAtPosition(const sead::Vector3f& pos, s32 scale_level);
void resetRemainsMapState();
void startShiekSensorPlusDownloadDemo(bool is_player_close);
bool isShiekSensorGaugeDemoPlaying();
void startShiekSensorGaugeDemo(s32 frame_count);

void openPorchWithCategory(s32 category);
void openPorchWithStockType(s32 stock_type);
void openPouchAddStockNum(s32 stock_type);
bool canOpenPouchAddStockNum();
bool isPauseMenuScreenNotClosed();
void openItemMenu(s32 menu_type);
void restorePouchForQuest();

void showMemoryPhoto(s32 photo_no);
void showPhoto(const sead::SafeString& actor_name);
void openThanksScreen();

int countCookResultsCheck(const sead::SafeString& name, s32 effect_type);
int countCookResultsAllOk(const sead::SafeString& name);

act::CreateEquipmentSlot getCreateEquipmentSlot(ui::PouchItemType type);
ui::EquipmentSlot getEquipmentSlot(act::CreateEquipmentSlot slot);
bool createEquipmentFromItem(const ui::PouchItem* item, const sead::SafeString& caller);

// 0x0000007100a95f5c
void sub_7100A95F5C(s32 value);

}  // namespace uking::ui
