#pragma once

#include <heap/seadHeap.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace ksys::qst {
class Quest;
}

namespace ksys::ui {

// These functions are implemented by the UI manager of the game (uking::ui::Manager).
// They do nothing if the UI manager has not been initialized.

bool showRupeeCountScreen(bool show);
void triggerRupeeCountScreen();
void initRupeeCounter();
bool isRupeeCounterActive();
/// Checks whether items can be added to the pouch.
bool checkWeaponFreeSlot(const sead::SafeString& name, int count);
void increasePouchNum(const sead::SafeString& name, int count);
/// @return the number of free slots for materials, meals and so on.
int checkVacancyItem();
int getItemValue(const sead::SafeString& name);
int getPorchNum(const sead::SafeString& name);
bool showQuestStarted(qst::Quest* quest);
bool showQuestStepUpdated(qst::Quest* quest);
bool showQuestCompleted(qst::Quest* quest);
bool isQuestNameOpening();
bool findDungeonNameForPosition(const sead::Vector3f& pos, sead::BufferedSafeString* name);
void sub_7100EDC458();
void sub_7100EDC470();
void sub_7100EDC488();
bool sub_7100EDC4A0();
bool isMenuActive();
void requestPouchMenuOpen();
void requestItemMenuOpen();
void calcManager();
void advanceMenuCloseState();
void createAndLoadScreenIfNeeded(int screen_id, void* x);
bool isScreenInStageUnloadList(int screen_id);
bool isResidentScreen(int screen_id);
bool isManagerPaused();
void sub_7100EDC59C(bool x);
bool getCookEffectItemName(const sead::SafeString& item, int effect, void* message);
bool isDebugBoardInactive();
void clearControllerInput();
void sub_7100EDC608(int x);
void closeFadeStatusScreen();
void sub_7100EDC638(bool x);
/// @return whether an event takes place at a stable or at a horse god fountain.
bool needsHorseLayout(const sead::SafeString& event_name);
void loadHorseLayout(sead::Heap* heap);
/// @return whether the layout has been loaded.
bool loadHorseLayoutRes();
bool hasHorseLayoutLoadFailed();
void unloadHorseLayout();
bool isChallengeWinOpen();
bool isCameraRuneInUse();
void openOrCloseScreen83(bool open);

/// Updates the number of frames during which the menu cannot be opened.
void calcMenuOpenDelay();

void applyScreenFade(float progress);

}  // namespace ksys::ui
