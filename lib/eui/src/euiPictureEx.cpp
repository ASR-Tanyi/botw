#include "eui/euiPictureEx.h"
#include "eui/euiUtil.h"

namespace eui {

PictureEx::PictureEx(const nn::ui2d::ResPicture* block, const nn::ui2d::ResPicture* override_block,
                     const nn::ui2d::BuildArgSet& arg)
    : Picture(nullptr, GetGfxDevice(), block, override_block, arg) {}

PictureEx::PictureEx(const PictureEx& other) : Picture(other, GetGfxDevice()) {}

}  // namespace eui
