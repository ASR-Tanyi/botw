#pragma once

#include <eui/euiScreen.h>

namespace ksys::ui {

/// The base class of all screens.
class ScreenBase : public eui::Screen {
    SEAD_RTTI_OVERRIDE(ScreenBase, eui::Screen)
public:
    ScreenBase();

    // 0x00000071010a9b44
    void sub_71010A9B44(bool inactive);

    const char* replacePartsLayoutName(const char* name, eui::PartsEx* parts,
                                       eui::LayoutEx* layout) override;
    void beforeInitializeTextBox(eui::TextBoxEx* text_box, eui::LayoutEx* layout,
                                 const nn::ui2d::BuildArgSet& arg) override;

protected:
    const char* getArchiveName_() const override;
    void doSetupDrawInfo_() override;
    nn::ui2d::ResourceAccessor* doCreateResourceAccessor_(sead::Heap* heap) override;
    eui::TagProcessor* doCreateTagProcessor_(sead::Heap* heap) override;
    void doInitialize_(sead::Heap* heap) override;
    f32 getAnimationStep_() const override;
    void* getSlink2ResourceList_(xlink2::UserInstanceSLink* user) const override;
    void updateButton_() override;
    void registerController_() override;
    void createSoundLink2User_(sead::Heap* heap) override;
};
static_assert(sizeof(ScreenBase) == 0x108);

}  // namespace ksys::ui
