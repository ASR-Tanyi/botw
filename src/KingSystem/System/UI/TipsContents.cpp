#include "KingSystem/System/UI/TipsContents.h"
#include <container/seadBuffer.h>
#include <eui/euiAnimator.h>
#include <eui/euiLayoutEx.h>
#include <eui/euiMessageMgr.h>
#include <eui/euiMessageSet.h>
#include <eui/euiMessageString.h>
#include "KingSystem/GameData/gdtManager.h"

namespace ksys::ui {

namespace {

struct TipInfo {
    /// The frame of the size animation.
    s32 size;
    /// The frames of the pattern animations of the pictures.
    s32 patterns[3];
};

constexpr TipInfo cTipInfo[] = {
    {0, {23, -1, -1}}, {2, {0, 33, 4}},  {0, {33, -1, -1}}, {1, {17, 33, -1}}, {0, {7, -1, -1}},
    {0, {8, -1, -1}},  {0, {0, -1, -1}}, {1, {2, 2, -1}},   {0, {8, -1, -1}},  {0, {0, -1, -1}},
    {1, {30, 4, -1}},  {1, {0, 4, -1}},  {2, {0, 18, 33}},  {2, {0, 22, 33}},  {0, {7, -1, -1}},
    {4, {22, 34, 4}},  {1, {7, 7, -1}},  {0, {9, -1, -1}},  {6, {-1, -1, -1}}, {6, {-1, -1, -1}},
    {0, {12, -1, -1}}, {0, {8, -1, -1}}, {0, {1, -1, -1}},  {1, {14, 29, -1}}, {1, {13, 29, -1}},
    {2, {2, 14, 29}},  {2, {2, 13, 29}}, {1, {11, 29, -1}}, {1, {3, 3, -1}},
};

const sead::Buffer<const TipInfo> sTipInfo(std::size(cTipInfo), cTipInfo);

const sead::SafeString sTipLabels[] = {
    "Guide_Squat",          "Guide_Surfing",     "Guide_Parashawl",     "Guide_Jump",
    "Guide_Attack",         "Guide_Pause",       "Guide_Attention",     "Guide_Bow",
    "Guide_Quest",          "Guide_Shield",      "Guide_Scope",         "Guide_GurdJust",
    "Guide_BackStep",       "Guide_SideStep",    "Guide_JumpAtack",     "Guide_SandSeal",
    "Guide_SpinAtack",      "Guide_PadMenu",     "Guide_amiibo",        "Guide_amiibo",
    "Guide_Whistle",        "Guide_SystemMenu",  "Guide_ItemUse",       "Guide_ShortCutSword",
    "Guide_ShortCutShield", "Guide_ShortCutBow", "Guide_ShortCutArrow", "Guide_ShortCutItem",
    "Guide_Throw",
};

const sead::Buffer<const sead::SafeString> sTipLabelBuffer(std::size(sTipLabels), sTipLabels);

const sead::SafeString sMessageFile = "EventFlowMsg/OperationGuide";

}  // namespace

TipsContents::TipsContents() = default;

TipsContents::~TipsContents() = default;

bool TipsContents::isTipFlagOn(TipType type) {
    bool value = false;
    if (type == TipType::AmiiboFirst)
        gdt::Manager::instance()->getParam().get().getBool(&value, "Guide_amiibo_f");
    else
        gdt::Manager::instance()->getParam().get().getBool(&value, sTipLabelBuffer[s32(type)]);
    return value;
}

void TipsContents::initialize(eui::LayoutEx* layout) {
    if (!layout)
        return;

    mLayout = layout;
    mSizeAnimator = mLayout->createAnimatorAuto("Size", false);

    sead::FixedSafeString<32> name;
    for (s32 i = 0; i < mImages.size(); ++i) {
        name.format("Pa_Image_%02d", i);
        auto& image = mImages[i];
        image.layout = mLayout->findPartsLayout(name.cstr());
        if (image.layout) {
            image.pattern_animator = image.layout->createAnimatorAuto("TexPattern", false);
            image.text_animator = image.layout->createAnimatorAuto("GuideIn", false);
        }
    }
}

void TipsContents::initializeAmiibo(eui::LayoutEx* layout, eui::Animator* type_animator) {
    mAmiiboLayout = layout;
    mTypeAnimator = type_animator;
    if (layout) {
        mAmiiboTypeAnimator =
            layout->findPartsLayout("Pa_AmiiboIllust_00")->createAnimatorAuto("Type", false);
    }
}

void TipsContents::setTip(TipType type) {
    const auto* messages = eui::MessageMgr::instance()->getMessageSet(sMessageFile);
    setTip(type, messages, sTipLabelBuffer[s32(type)]);
}

bool TipsContents::findTitle(TipType type, eui::MessageString* title) {
    const auto* messages = eui::MessageMgr::instance()->getMessageSet(sMessageFile);
    if (!messages)
        return false;

    *title = messages->tryFindMessage(sTipLabelBuffer[s32(type)].cstr());
    return title->getText() != nullptr;
}

}  // namespace ksys::ui
