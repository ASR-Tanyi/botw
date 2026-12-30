#include "eui/euiBoundingEx.h"

namespace eui {

BoundingEx::BoundingEx(const nn::ui2d::ResBounding* block,
                       const nn::ui2d::ResBounding* override_block,
                       const nn::ui2d::BuildArgSet& arg)
    : Bounding(block, override_block, arg) {}

BoundingEx::BoundingEx(const BoundingEx& other) : Bounding(other) {}

}  // namespace eui
