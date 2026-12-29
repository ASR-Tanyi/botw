#pragma once

#include "KingSystem/Physics/System/physUserTag.h"

namespace ksys::chm {

class ElementInstance;

/// Attached to the rigid bodies of chemical elements.
// TODO: incomplete
class ElementUserTag : public phys::UserTag {
    SEAD_RTTI_OVERRIDE(ElementUserTag, phys::UserTag)
public:
    ElementInstance* getInstance() const;

private:
    struct Element {
        void* _0;
        void* _8;
        ElementInstance* instance;
    };

    Element* mElement = nullptr;
};

inline ElementInstance* ElementUserTag::getInstance() const {
    return mElement ? mElement->instance : nullptr;
}

}  // namespace ksys::chm
