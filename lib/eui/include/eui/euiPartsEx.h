#pragma once

#include <nn/ui2d/ui2d_Parts.h>

namespace eui {

class LayoutEx;

class PartsEx : public nn::ui2d::Parts {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::Parts)

    PartsEx(const nn::ui2d::ResParts* block, const nn::ui2d::ResParts* override_block,
            const nn::ui2d::BuildArgSet& arg);
    PartsEx(const PartsEx& other);
    ~PartsEx() override = default;

    LayoutEx* getLayoutEx() const;
};
static_assert(sizeof(PartsEx) == sizeof(nn::ui2d::Parts));

}  // namespace eui
