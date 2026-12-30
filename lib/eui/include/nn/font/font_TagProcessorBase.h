/**
 * @file font_TagProcessorBase.h
 * @brief Handles the control codes of strings that are printed.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/font/font_Font.h>
#include <nn/font/font_Util.h>

namespace nn::font {

template <typename CharType>
class TextWriterBase;

template <typename CharType>
struct PrintContext {
    /* 0x00 */ TextWriterBase<CharType>* writer;
    /// The rest of the string.
    /* 0x08 */ const CharType* str;
    /* 0x10 */ const CharType* strEnd;
    /* 0x18 */ f32 xOrigin;
    /* 0x1c */ f32 yOrigin;
    /* 0x20 */ f32 hScale;
    /* 0x24 */ f32 vScale;
    /* 0x28 */ u32 flags;
    /* 0x2c */ CharType prevCode;
};

template <typename CharType>
class TagProcessorBase {
public:
    enum Operation {
        Operation_Default = 0,
        Operation_NoCharSpace = 1,
        Operation_CharSpace = 2,
        Operation_NextLine = 3,
        Operation_EndDraw = 4,
    };

    NN_RUNTIME_TYPEINFO_BASE()

    TagProcessorBase();
    virtual ~TagProcessorBase();

    virtual Operation Process(u32 code, PrintContext<CharType>* context);
    virtual Operation CalculateRect(Rectangle* rect, PrintContext<CharType>* context, u32 code);
    virtual void BeginPrint(PrintContext<CharType>* context);
    virtual void EndPrint(PrintContext<CharType>* context);
    virtual void BeginCalculateRect(PrintContext<CharType>* context);
    virtual void EndCalculateRect(PrintContext<CharType>* context);
};

}  // namespace nn::font
