#include "KingSystem/XLink/xlinkHandles.h"
#include <xlink2/xlink2Event.h>

namespace ksys::xlink {

namespace {

inline bool isHandleActive(const xlink2::Handle& handle_) {
    auto& handle = const_cast<xlink2::Handle&>(handle_);
    return handle.getEvent() && s32(handle.getEvent()->getCreateId()) == handle.getCreateId();
}

}  // namespace

bool Handles::isActive(LinkType type) const {
    switch (type) {
    case LinkType::ELink:
        return isHandleActive(elink);
    case LinkType::SLink:
        return isHandleActive(slink);
    case LinkType::Both:
        return isHandleActive(elink) && isHandleActive(slink);
    }
    return false;
}

bool Handles::isActive() const {
    return isHandleActive(elink) || isHandleActive(slink);
}

}  // namespace ksys::xlink
