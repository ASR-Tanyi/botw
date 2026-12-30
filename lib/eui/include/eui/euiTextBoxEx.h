#pragma once

#include <nn/font/font_WordWrapping.h>
#include <nn/ui2d/ui2d_TextBox.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include "eui/euiControlBase.h"
#include "message/seadMessageSet.h"

namespace eui {

class LayoutEx;
class MessageString;

/// A text box that supports the tags of messages.
class TextBoxEx : public nn::ui2d::TextBox {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::TextBox)

    TextBoxEx(const nn::ui2d::ResTextBox* block, const nn::ui2d::ResTextBox* override_block,
              const nn::ui2d::BuildArgSet& arg, InitializeStringParam* param);
    TextBoxEx(const TextBoxEx& other, LayoutEx* layout);
    ~TextBoxEx() override = default;

    void InitializeString(nn::ui2d::BuildResultInformation* info, nn::gfx::Device* device,
                          const nn::ui2d::BuildArgSet& arg,
                          const InitializeStringParam& param) override;
    using TextBox::SetString;
    u16 SetString(const u16* string, u16 dst_idx) override;
    u16 SetString(const u16* string, u16 dst_idx, u16 length) override;

    /// @return the length of the text that is displayed.
    u16 setMessageString(const MessageString& message, void* user_data);
    /// @param has_page  [out] Whether the message has the page.
    u16 setMessageStringWithPage(const MessageString& message, bool* has_page, u32 page, bool a4,
                                 void* user_data);
    u16 setStringWithPage(const char16* string, u16 length, bool* has_page, u32 page, bool a5,
                          void* user_data);
    void processAppTag(sead::IDelegate1<const sead::MessageSet<char16>::TagInfo*>* callback);
    void setTextOverWarningMargin(f32 margin);

protected:
    bool
    InitializeStringWithTextSearcherInfo(nn::gfx::Device* device, const nn::ui2d::BuildArgSet& arg,
                                         const nn::ui2d::TextSearcher::TextInfo& info) override;

public:
    virtual u16 setStringNoPreproces(const char16* string, u16 length);

protected:
    class WordWrapCallback : public nn::font::WordWrapCallback {
    public:
        explicit WordWrapCallback(const nn::font::TextWriterBase<u16>* writer) : mWriter(writer) {}

        const u16* GetLineBreakLimit(const u16* str, const u16* str_end) override;

    private:
        const nn::font::TextWriterBase<u16>* mWriter;
    };

    virtual u16 doSetString_(const char16* string, u16 length, bool* has_page, s32 page, bool a5,
                             void* user_data);
    virtual s32 doPreprocess_(sead::BufferedSafeStringBase<char16>* out, u32* out_length,
                              u32* out_line_num, const char16* string, u32 length, s32 page,
                              bool a7, void* user_data);
    virtual void adjustText_(LayoutEx* layout);
    virtual bool getTextAdjustMinScale_(f32* scale);
    virtual bool isWordwrapOn_();
    /// @return whether the text is changed after the text box was built.
    virtual bool isTextChangeOn_() const;
    virtual bool getLetterAnimSpeed_(f32* speed);

public:
    virtual void createLetterAnimControl_(ControlList* controls, LayoutEx* layout);

private:
    /// @return the number of lines that fit into the text box.
    u32 calcMaxLineNum_() const;
    f32 calcTextWidth_();
};
static_assert(sizeof(TextBoxEx) == sizeof(nn::ui2d::TextBox));

}  // namespace eui
