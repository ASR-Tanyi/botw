#include "eui/euiPartsEx.h"

namespace eui {

PartsEx::PartsEx(const nn::ui2d::ResParts* block, const nn::ui2d::ResParts* override_block,
                 const nn::ui2d::BuildArgSet& arg)
    : Parts(block, override_block, arg) {}

PartsEx::PartsEx(const PartsEx& other) : Parts(other) {}

}  // namespace eui
