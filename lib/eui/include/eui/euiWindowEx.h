#pragma once

#include <nn/ui2d/ui2d_Window.h>

namespace eui {

class WindowEx : public nn::ui2d::Window {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::Window)

    WindowEx(const nn::ui2d::ResWindow* block, const nn::ui2d::ResWindow* override_block,
             const nn::ui2d::BuildArgSet& arg);
    WindowEx(const WindowEx& other);
    ~WindowEx() override = default;
};
static_assert(sizeof(WindowEx) == sizeof(nn::ui2d::Window));

}  // namespace eui
