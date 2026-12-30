#include "eui/euiWindowEx.h"
#include "eui/euiUtil.h"

namespace eui {

WindowEx::WindowEx(const nn::ui2d::ResWindow* block, const nn::ui2d::ResWindow* override_block,
                   const nn::ui2d::BuildArgSet& arg)
    : Window(nullptr, GetGfxDevice(), block, override_block, arg) {}

WindowEx::WindowEx(const WindowEx& other) : Window(other, GetGfxDevice()) {}

}  // namespace eui
