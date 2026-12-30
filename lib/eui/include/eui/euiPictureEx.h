#pragma once

#include <nn/ui2d/ui2d_Picture.h>

namespace eui {

class PictureEx : public nn::ui2d::Picture {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::Picture)

    PictureEx(const nn::ui2d::ResPicture* block, const nn::ui2d::ResPicture* override_block,
              const nn::ui2d::BuildArgSet& arg);
    PictureEx(const PictureEx& other);
    ~PictureEx() override = default;
};
static_assert(sizeof(PictureEx) == sizeof(nn::ui2d::Picture));

}  // namespace eui
