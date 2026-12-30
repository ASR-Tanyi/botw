#include "KingSystem/System/UI/ScreenUtil.h"
#include <eui/euiScreenMgr.h>
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/System/UI/ScreenFade.h"
#include "KingSystem/System/UI/ScreenFadeDemo.h"
#include "KingSystem/System/UI/ScreenId.h"
#include "KingSystem/System/UI/ScreenLoadSaveIcon.h"
#include "KingSystem/System/UIGlue.h"

namespace ksys::ui {

template <typename T>
static T* getScreen(ScreenId id) {
    return sead::DynamicCast<T>(eui::ScreenMgr::instance()->getScreen(id));
}

void showLoadIcon(bool show) {
    auto* screen = getScreen<ScreenLoadSaveIcon>(ScreenId_LoadSaveIcon);
    if (!screen)
        return;
    screen->setLoading(show);
    if (show)
        screen->open(eui::Screen::OpenOption_1);
}

void showSaveIcon(bool show) {
    auto* screen = getScreen<ScreenLoadSaveIcon>(ScreenId_LoadSaveIcon);
    if (!screen)
        return;
    screen->setSaving(show);
    if (show)
        screen->open(eui::Screen::OpenOption_1);
}

bool isFadeScreenOpen() {
    if (!eui::ScreenMgr::instance())
        return false;
    const auto* fade_demo = getScreen<ScreenFadeDemo>(ScreenId_FadeDemo);
    if (fade_demo && !fade_demo->isClosed())
        return true;

    if (!eui::ScreenMgr::instance())
        return false;
    const auto* fade = getScreen<ScreenFade>(ScreenId_Fade);
    return fade && !fade->isClosed();
}

void warnJoyConWirelessStyle() {
    s32 count = 0;
    if (gdt::Manager::instance()->getParam().get().getS32(&count,
                                                          "JoyConWirelessStyleWarningCount") &&
        count < 5) {
        auto* screen = getScreen<ScreenBaseEx>(ScreenId_ChangeControllerNN);
        if (screen && screen->isClosed()) {
            screen->open(eui::Screen::OpenOption_1);
            gdt::Manager::instance()->setS32(count + 1, "JoyConWirelessStyleWarningCount");
        }
    }
}

void applyScreenFade(float progress) {
    if (!eui::ScreenMgr::instance())
        return;
    if (auto* fade = getScreen<ScreenFade>(ScreenId_Fade))
        fade->setProgress(progress);
}

}  // namespace ksys::ui
