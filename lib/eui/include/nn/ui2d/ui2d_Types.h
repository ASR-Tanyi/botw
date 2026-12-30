/**
 * @brief Basic types of the 2D UI library.
 */

#pragma once

#include <basis/seadTypes.h>
#include <nn/util/util_MathTypes.h>

namespace nn::ui2d {

struct Size {
    void Set(f32 width_, f32 height_) {
        width = width_;
        height = height_;
    }

    f32 width;
    f32 height;
};

}  // namespace nn::ui2d
