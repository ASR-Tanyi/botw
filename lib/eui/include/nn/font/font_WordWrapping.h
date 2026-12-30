/**
 * @file font_WordWrapping.h
 * @brief Automatic line breaks.
 */

#pragma once

#include <basis/seadTypes.h>

namespace nn::font {

class WordWrapCallback {
public:
    /// @return the last position at which the line can be broken.
    virtual const u16* GetLineBreakLimit(const u16* str, const u16* str_end) = 0;
};

struct WordWrapConfig {
    u32 maxLineCount;
};

class WordWrapping {
public:
    static void CalculateWordWrapping(u32* out_length, u16* out, u32 out_size, const u16* str,
                                      u32 length, WordWrapCallback& callback,
                                      const WordWrapConfig& config);
};

}  // namespace nn::font
