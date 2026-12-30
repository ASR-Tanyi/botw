#include "KingSystem/System/UI/UI.h"

namespace ksys::ui {

SEAD_SINGLETON_DISPOSER_IMPL(UI)

UI::~UI() = default;

f32 UI::getRubyScale() const {
    return 0.53;
}

f32 UI::getRubyBaseLineOffset() const {
    return -3.0;
}

}  // namespace ksys::ui
