#pragma once

// TODO: move this to agl.

#include <hostio/seadHostIONode.h>

namespace agl::utl {

/// A series of filters that are applied to a texture.
class MultiFilter : public sead::hostio::Node {
public:
    MultiFilter();
    virtual ~MultiFilter();
};

}  // namespace agl::utl
