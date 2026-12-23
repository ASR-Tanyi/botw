#pragma once

#include <math/seadMatrix.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>

namespace ksys::act {
class Actor;
}

namespace ksys::xlink {

enum class LinkType {
    ELink = 0,
    SLink = 1,
    Both = 2,
};

/// Handles for an effect and the sound that belongs to it.
struct Handles {
    void setMtx(const sead::Matrix34f& mtx);
    bool isActive(LinkType type) const;
    bool isActive() const;
    void fade();

    xlink2::HandleELink elink;
    xlink2::HandleSLink slink;
};

}  // namespace ksys::xlink
