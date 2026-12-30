/**
 * @file ui2d_TextSearcher.h
 * @brief Interface that provides the initial texts of text boxes.
 */

#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

class Layout;
class TextBox;

class TextSearcher {
public:
    struct TextInfo {
        const char16* text;
        s32 length;
        /// The number of characters to allocate.
        s32 bufferLength;
        /// Overrides bufferLength if it is not -1.
        s32 forceAssignBufferLength;
    };

    struct TextInfoUtf8 {
        const char* text;
        s32 length;
        s32 bufferLength;
        s32 forceAssignBufferLength;
    };

    virtual ~TextSearcher() {}
    /// @param message_id  Null if the text box does not have a message ID.
    virtual void SearchText(TextInfo* info, const char* message_id, Layout* layout,
                            TextBox* text_box, Layout* parts_layout) = 0;
    virtual void SearchTextUtf8(TextInfoUtf8* info, const char* message_id, Layout* layout,
                                TextBox* text_box, Layout* parts_layout) {}
};

}  // namespace nn::ui2d
