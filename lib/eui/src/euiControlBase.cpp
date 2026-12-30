#include "eui/euiControlBase.h"

namespace eui {

const char* ControlBase::getClassName() const {
    return "ControlBase";
}

ControlBase::ControlBase() = default;

ControlBase::~ControlBase() = default;

void ControlBase::Update(f32 step) {}

}  // namespace eui
