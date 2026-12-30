#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>

namespace eui {
class Animator;
class LayoutEx;
class MessageSet;
class MessageString;
}  // namespace eui

namespace ksys::ui {

/// The first tips correspond to the labels of EventFlowMsg/OperationGuide.
enum class TipType {
    Squat = 0,
    Surfing = 1,
    Parashawl = 2,
    Jump = 3,
    Attack = 4,
    Pause = 5,
    Attention = 6,
    Bow = 7,
    Quest = 8,
    Shield = 9,
    Scope = 10,
    GuardJust = 11,
    BackStep = 12,
    SideStep = 13,
    JumpAttack = 14,
    SandSeal = 15,
    SpinAttack = 16,
    PadMenu = 17,
    Amiibo = 18,
    /// The amiibo tip is shown for the first time.
    AmiiboFirst = 19,
    Whistle = 20,
    SystemMenu = 21,
    ItemUse = 22,
    ShortCutSword = 23,
    ShortCutShield = 24,
    ShortCutBow = 25,
    ShortCutArrow = 26,
    ShortCutItem = 27,
    Throw = 28,
    Num = 29,
};

/// The text and the pictures of a tip.
class TipsContents {
public:
    TipsContents();
    virtual ~TipsContents();

    /// Checks the flag of a tip.
    static bool isTipFlagOn(TipType type);
    static bool findTitle(TipType type, eui::MessageString* title);

    void initialize(eui::LayoutEx* layout);
    void initializeAmiibo(eui::LayoutEx* layout, eui::Animator* type_animator);
    void setTip(TipType type, const eui::MessageSet* messages, const sead::SafeString& label);
    void setTip(TipType type);

private:
    struct Image {
        eui::LayoutEx* layout = nullptr;
        eui::Animator* pattern_animator = nullptr;
        eui::Animator* text_animator = nullptr;
    };

    /* 0x08 */ eui::LayoutEx* mLayout = nullptr;
    /* 0x10 */ eui::Animator* mSizeAnimator = nullptr;
    /* 0x18 */ sead::SafeArray<Image, 4> mImages;
    /* 0x78 */ eui::LayoutEx* mAmiiboLayout = nullptr;
    /* 0x80 */ eui::Animator* mTypeAnimator = nullptr;
    /* 0x88 */ eui::Animator* mAmiiboTypeAnimator = nullptr;
};
static_assert(sizeof(TipsContents) == 0x90);

}  // namespace ksys::ui
