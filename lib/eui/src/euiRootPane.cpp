#include "eui/euiRootPane.h"
#include "eui/euiLayoutEx.h"

namespace eui {

RootPane::RootPane(const nn::ui2d::ResPane* block, const nn::ui2d::BuildArgSet& arg)
    : Pane(block, arg), mLayout(static_cast<LayoutEx*>(arg.pBodyLayout)) {}

RootPane::RootPane(const RootPane& other, LayoutEx* layout) : Pane(other), mLayout(layout) {}

RootPane::~RootPane() = default;

}  // namespace eui
