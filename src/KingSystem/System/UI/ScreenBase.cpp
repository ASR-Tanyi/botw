#include "KingSystem/System/UI/ScreenBase.h"
#include <container/seadSafeArray.h>
#include <eui/euiArcResourceMgr.h>
#include <eui/euiButtonGroup.h>
#include <eui/euiConstantBuffer.h>
#include <eui/euiFontMgr.h>
#include <eui/euiMultiArcResourceAccessor.h>
#include <eui/euiPartsEx.h>
#include <eui/euiScalableFontMgr.h>
#include <eui/euiScalableFontTextBoxEx.h>
#include <eui/euiScreenMgr.h>
#include <eui/euiUIController.h>
#include <eui/euiUtil.h>
#include <nn/font/font_ScalableFont.h>
#include <nn/ui2d/ui2d_DynamicCast.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include "KingSystem/Framework/frmSeadController.h"
#include "KingSystem/Sound/sndSoundMgr.h"
#include "KingSystem/System/UI/ScreenId.h"
#include "KingSystem/System/UI/TagProcessor.h"

namespace ksys::ui {

ScreenBase::ScreenBase() = default;

void ScreenBase::sub_71010A9B44(bool inactive) {}

const char* ScreenBase::replacePartsLayoutName(const char* name, eui::PartsEx* parts,
                                               eui::LayoutEx* layout) {
    const auto* data = parts->FindExtUserDataByName("ReplacePartsForNN");
    if (data && data->GetType() == nn::ui2d::ResExtUserData::Type_String)
        return data->GetString();
    return name;
}

struct BitmapFontSize {
    const char* name;
    s32 width;
    s32 height;
};

/// The character sizes of the bitmap fonts that are replaced by scalable fonts.
static const sead::SafeArray<BitmapFontSize, 4> sBitmapFontSizes = {{
    {"Normal_00.bffnt", 31, 39},
    {"NormalS_00.bffnt", 24, 30},
    {"Caption_00.bffnt", 19, 22},
    {"Special_00.bffnt", 92, 110},
}};

void ScreenBase::beforeInitializeTextBox(eui::TextBoxEx* text_box, eui::LayoutEx* layout,
                                         const nn::ui2d::BuildArgSet& arg) {
    if (!nn::font::IsDerivedFrom<eui::ScalableFontTextBoxEx>(text_box))
        return;

    const auto* font_mgr = eui::FontMgr::instance()->getScalableFontMgr();
    if (!font_mgr)
        return;

    const auto* font = static_cast<const nn::font::ScalableFont*>(text_box->GetFont());
    const sead::SafeString font_name = font_mgr->findFontName(font);
    for (auto it = sBitmapFontSizes.begin(), end = sBitmapFontSizes.end(); it != end; ++it) {
        if (font_name == it->name) {
            nn::ui2d::Size size = text_box->GetFontSize();
            const f32 scale_x = size.width / it->width;
            const f32 scale_y = size.height / it->height;
            size.width = scale_x * font->GetWidth();
            size.height = scale_y * font->GetHeight();
            text_box->SetFontSize(size);
            break;
        }
    }
}

void ScreenBase::doInitialize_(sead::Heap* heap) {
    eui::Screen::doInitialize_(heap);
}

void ScreenBase::updateButton_() {
    if (!isEnableControl())
        return;

    if (!mIsTouchDevice) {
        mButtonGroup->Update(nullptr, false, false, false);
    } else if (mUIController->isPointerOn() && isAllowedHit_()) {
        const auto rect = mLayout->GetLayoutRect();
        const sead::Vector2f pos(mUIController->getPointer().x * rect.GetWidth() * 0.5f,
                                 mUIController->getPointer().y * rect.GetHeight() * -0.5f);
        mButtonGroup->Update(&pos, mUIController->isTouchTrig(), mUIController->isTouchRelease(),
                             mUIController->isTouchRepeat());
    } else {
        mButtonGroup->Update(nullptr, false, mUIController->isTouchRelease(), false);
    }
}

void ScreenBase::registerController_() {
    if (isEnableControl())
        mUIController->registerWith(frm::SeadController::getInstance(), false);
}

eui::TagProcessor* ScreenBase::doCreateTagProcessor_(sead::Heap* heap) {
    return new (heap) TagProcessor(mScreenMgr->getMessageMgr(), mScreenMgr->getFontMgr());
}

f32 ScreenBase::getAnimationStep_() const {
    return eui::ScreenMgr::instance()->getAnimationStep();
}

void* ScreenBase::getSlink2ResourceList_(xlink2::UserInstanceSLink* user) const {
    return snd::SoundMgr::instance()->getResourceMgr()->getAssetInfoReader();
}

void ScreenBase::doSetupDrawInfo_() {
    mDrawInfo->SetGraphicsResource(mScreenMgr->getGraphicsResource());
    eui::SetupDrawInfoPerspective(mDrawInfo, mLayout->GetLayoutSize(), sead::Mathf::deg2rad(40));
    mScreenMgr->getConstantBuffer()->setToDrawInfo(mDrawInfo);
}

const char* ScreenBase::getArchiveName_() const {
    return "Common";
}

static void attachArchive(eui::MultiArcResourceAccessor* accessor, const char* name) {
    if (auto* resource = accessor->getArcResourceMgr()->findArcResource(name))
        accessor->attachArchive(resource->getData(), resource->getTextureFile());
}

nn::ui2d::ResourceAccessor* ScreenBase::doCreateResourceAccessor_(sead::Heap* heap) {
    auto* accessor = eui::Screen::doCreateResourceAccessor_(heap);
    if (!accessor || !nn::font::IsDerivedFrom<eui::MultiArcResourceAccessor>(accessor))
        return accessor;

    auto* multi_accessor = static_cast<eui::MultiArcResourceAccessor*>(accessor);
    if (mId == ScreenId_Title)
        attachArchive(multi_accessor, "Title");
    if (mId == ScreenId_ShopHorse)
        attachArchive(multi_accessor, "Horse");
    if (mId == ScreenId_BootUp || mId == ScreenId_BootUp2)
        attachArchive(multi_accessor, "BootUp");
    if (mId == ScreenId_AppMenuBtn)
        attachArchive(multi_accessor, "Test");

    if (auto* resource = multi_accessor->getArcResourceMgr()->findArcResource(getLayoutName_()))
        multi_accessor->attachArchive(resource->getData(), resource->getTextureFile());
    return accessor;
}

void ScreenBase::createSoundLink2User_(sead::Heap* heap) {
    eui::Screen::createSoundLink2User_(heap);
}

}  // namespace ksys::ui
