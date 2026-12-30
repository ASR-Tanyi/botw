#pragma once

#include <nn/ui2d/ui2d_Bounding.h>

namespace eui {

class BoundingEx : public nn::ui2d::Bounding {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::Bounding)

    BoundingEx(const nn::ui2d::ResBounding* block, const nn::ui2d::ResBounding* override_block,
               const nn::ui2d::BuildArgSet& arg);
    BoundingEx(const BoundingEx& other);
    ~BoundingEx() override = default;
};
static_assert(sizeof(BoundingEx) == sizeof(nn::ui2d::Bounding));

}  // namespace eui
