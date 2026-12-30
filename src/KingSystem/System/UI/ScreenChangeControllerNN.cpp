#include "KingSystem/System/UI/ScreenChangeControllerNN.h"

namespace ksys::ui {

ScreenChangeControllerNN::ScreenChangeControllerNN() = default;

void ScreenChangeControllerNN::onUpdate_() {
    if (isOpened())
        close(CloseOption_4);
}

}  // namespace ksys::ui
