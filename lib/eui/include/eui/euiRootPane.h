#pragma once

#include <nn/ui2d/ui2d_Pane.h>
#include <nn/ui2d/ui2d_Types.h>

namespace eui {

class LayoutEx;

/// The root pane of a layout.
class RootPane : public nn::ui2d::Pane {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::Pane)

    RootPane(const nn::ui2d::ResPane* block, const nn::ui2d::BuildArgSet& arg);
    RootPane(const RootPane& other, LayoutEx* layout);
    ~RootPane() override;

    LayoutEx* getLayout() const { return mLayout; }

private:
    LayoutEx* mLayout;
};
static_assert(sizeof(RootPane) == 0xf0);

}  // namespace eui
