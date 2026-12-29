#include "KingSystem/System/UIGlue.h"

namespace ksys::ui {

// These are set by uking::ui::Manager::init.
bool (*sShowRupeeCountScreenHandler)(bool show);
void (*sTriggerRupeeCountScreenHandler)();
void (*sInitRupeeCounterHandler)();
bool (*sIsRupeeCounterActiveHandler)();
bool (*sCheckWeaponFreeSlotHandler)(const sead::SafeString& name, int count);
void (*sIncreasePouchNumHandler)(const sead::SafeString& name, int count);
int (*sCheckVacancyItemHandler)();
int (*sGetItemValueHandler)(const sead::SafeString& name);
int (*sGetPorchNumHandler)(const sead::SafeString& name);
bool (*sShowQuestStartedHandler)(qst::Quest* quest);
bool (*sShowQuestStepUpdatedHandler)(qst::Quest* quest);
bool (*sShowQuestCompletedHandler)(qst::Quest* quest);
bool (*sIsQuestNameOpeningHandler)();
bool (*sFindDungeonNameForPositionHandler)(const sead::Vector3f& pos,
                                           sead::BufferedSafeString* name);
void (*sSub_7100EDC458Handler)();
void (*sSub_7100EDC470Handler)();
void (*sSub_7100EDC488Handler)();
bool (*sSub_7100EDC4A0Handler)();
bool (*sIsMenuActiveHandler)();
void (*sRequestPouchMenuOpenHandler)();
void (*sRequestItemMenuOpenHandler)();
void (*sCalcManagerHandler)();
void (*sAdvanceMenuCloseStateHandler)();
void (*sCreateAndLoadScreenIfNeededHandler)(int screen_id, void* x);
bool (*sIsScreenInStageUnloadListHandler)(int screen_id);
bool (*sIsResidentScreenHandler)(int screen_id);
bool (*sIsManagerPausedHandler)();
void (*sSub_7100EDC59CHandler)(bool x);
bool (*sGetCookEffectItemNameHandler)(const sead::SafeString& item, int effect, void* message);
bool (*sIsDebugBoardInactiveHandler)();
void (*sClearControllerInputHandler)();
void (*sSub_7100EDC608Handler)(int x);
void (*sCloseFadeStatusScreenHandler)();
void (*sSub_7100EDC638Handler)(bool x);
bool (*sNeedsHorseLayoutHandler)(const sead::SafeString& event_name);
void (*sLoadHorseLayoutHandler)(sead::Heap* heap);
bool (*sLoadHorseLayoutResHandler)();
bool (*sHasHorseLayoutLoadFailedHandler)();
void (*sUnloadHorseLayoutHandler)();
bool (*sIsChallengeWinOpenHandler)();
bool (*sIsCameraRuneInUseHandler)();
void (*sOpenOrCloseScreen83Handler)(bool open);

s32 sMenuOpenDelay;

void calcMenuOpenDelay() {
    if (sMenuOpenDelay > 0)
        --sMenuOpenDelay;
}

bool showRupeeCountScreen(bool show) {
    if (sShowRupeeCountScreenHandler)
        return sShowRupeeCountScreenHandler(show);
    return false;
}

void initRupeeCounter() {
    if (sInitRupeeCounterHandler)
        sInitRupeeCounterHandler();
}

bool isRupeeCounterActive() {
    if (sIsRupeeCounterActiveHandler)
        return sIsRupeeCounterActiveHandler();
    return false;
}

void triggerRupeeCountScreen() {
    if (sTriggerRupeeCountScreenHandler)
        sTriggerRupeeCountScreenHandler();
}

bool checkWeaponFreeSlot(const sead::SafeString& name, int count) {
    if (sCheckWeaponFreeSlotHandler)
        return sCheckWeaponFreeSlotHandler(name, count);
    return false;
}

void increasePouchNum(const sead::SafeString& name, int count) {
    if (sIncreasePouchNumHandler)
        sIncreasePouchNumHandler(name, count);
}

int checkVacancyItem() {
    if (sCheckVacancyItemHandler)
        return sCheckVacancyItemHandler();
    return 0;
}

int getItemValue(const sead::SafeString& name) {
    if (sGetItemValueHandler)
        return sGetItemValueHandler(name);
    return 0;
}

int getPorchNum(const sead::SafeString& name) {
    if (sGetPorchNumHandler)
        return sGetPorchNumHandler(name);
    return 0;
}

bool showQuestStarted(qst::Quest* quest) {
    if (sShowQuestStartedHandler)
        return sShowQuestStartedHandler(quest);
    return false;
}

bool showQuestStepUpdated(qst::Quest* quest) {
    if (sShowQuestStepUpdatedHandler)
        return sShowQuestStepUpdatedHandler(quest);
    return false;
}

bool showQuestCompleted(qst::Quest* quest) {
    if (sShowQuestCompletedHandler)
        return sShowQuestCompletedHandler(quest);
    return false;
}

bool isQuestNameOpening() {
    if (sIsQuestNameOpeningHandler)
        return sIsQuestNameOpeningHandler();
    return false;
}

bool findDungeonNameForPosition(const sead::Vector3f& pos, sead::BufferedSafeString* name) {
    if (sFindDungeonNameForPositionHandler)
        return sFindDungeonNameForPositionHandler(pos, name);
    return false;
}

void sub_7100EDC458() {
    if (sSub_7100EDC458Handler)
        sSub_7100EDC458Handler();
}

void sub_7100EDC470() {
    if (sSub_7100EDC470Handler)
        sSub_7100EDC470Handler();
}

void sub_7100EDC488() {
    if (sSub_7100EDC488Handler)
        sSub_7100EDC488Handler();
}

bool sub_7100EDC4A0() {
    if (sSub_7100EDC4A0Handler)
        return sSub_7100EDC4A0Handler();
    return false;
}

bool isMenuActive() {
    if (sIsMenuActiveHandler)
        return sIsMenuActiveHandler();
    return false;
}

void requestPouchMenuOpen() {
    if (sRequestPouchMenuOpenHandler)
        sRequestPouchMenuOpenHandler();
}

void requestItemMenuOpen() {
    if (sRequestItemMenuOpenHandler)
        sRequestItemMenuOpenHandler();
}

void calcManager() {
    if (sCalcManagerHandler)
        sCalcManagerHandler();
}

void advanceMenuCloseState() {
    if (sAdvanceMenuCloseStateHandler)
        sAdvanceMenuCloseStateHandler();
}

void createAndLoadScreenIfNeeded(int screen_id, void* x) {
    if (sCreateAndLoadScreenIfNeededHandler)
        sCreateAndLoadScreenIfNeededHandler(screen_id, x);
}

bool isScreenInStageUnloadList(int screen_id) {
    if (sIsScreenInStageUnloadListHandler)
        return sIsScreenInStageUnloadListHandler(screen_id);
    return false;
}

bool isResidentScreen(int screen_id) {
    if (sIsResidentScreenHandler)
        return sIsResidentScreenHandler(screen_id);
    return false;
}

bool isManagerPaused() {
    if (sIsManagerPausedHandler)
        return sIsManagerPausedHandler();
    return true;
}

void sub_7100EDC59C(bool x) {
    if (sSub_7100EDC59CHandler)
        sSub_7100EDC59CHandler(x);
}

bool getCookEffectItemName(const sead::SafeString& item, int effect, void* message) {
    if (sGetCookEffectItemNameHandler)
        return sGetCookEffectItemNameHandler(item, effect, message);
    return false;
}

bool isDebugBoardInactive() {
    if (sIsDebugBoardInactiveHandler)
        return sIsDebugBoardInactiveHandler();
    return true;
}

void clearControllerInput() {
    if (sClearControllerInputHandler)
        sClearControllerInputHandler();
}

void sub_7100EDC608(int x) {
    if (sSub_7100EDC608Handler)
        sSub_7100EDC608Handler(x);
}

void closeFadeStatusScreen() {
    if (sCloseFadeStatusScreenHandler)
        sCloseFadeStatusScreenHandler();
}

void sub_7100EDC638(bool x) {
    if (sSub_7100EDC638Handler)
        sSub_7100EDC638Handler(x);
}

bool needsHorseLayout(const sead::SafeString& event_name) {
    if (sNeedsHorseLayoutHandler)
        return sNeedsHorseLayoutHandler(event_name);
    return false;
}

void loadHorseLayout(sead::Heap* heap) {
    if (sLoadHorseLayoutHandler)
        sLoadHorseLayoutHandler(heap);
}

bool loadHorseLayoutRes() {
    if (sLoadHorseLayoutResHandler)
        return sLoadHorseLayoutResHandler();
    return false;
}

bool hasHorseLayoutLoadFailed() {
    if (sHasHorseLayoutLoadFailedHandler)
        return sHasHorseLayoutLoadFailedHandler();
    return false;
}

void unloadHorseLayout() {
    if (sUnloadHorseLayoutHandler)
        sUnloadHorseLayoutHandler();
}

bool isChallengeWinOpen() {
    if (sIsChallengeWinOpenHandler)
        return sIsChallengeWinOpenHandler();
    return false;
}

bool isCameraRuneInUse() {
    if (sIsCameraRuneInUseHandler)
        return sIsCameraRuneInUseHandler();
    return false;
}

void openOrCloseScreen83(bool open) {
    if (sOpenOrCloseScreen83Handler)
        sOpenOrCloseScreen83Handler(open);
}

}  // namespace ksys::ui
