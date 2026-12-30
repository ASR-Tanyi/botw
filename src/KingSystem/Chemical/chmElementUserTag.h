#pragma once

#include "KingSystem/Physics/System/physUserTag.h"

namespace ksys::chm {

class Element;
class ElementInstance;

/// Attached to the rigid bodies of chemical elements.
class ElementUserTag : public phys::UserTag {
    SEAD_RTTI_OVERRIDE(ElementUserTag, phys::UserTag)
public:
    explicit ElementUserTag(Element* element) : mElement(element) {}

    void onMaxPositionExceeded(phys::RigidBody* body) override;
    void onBodyShapeChanged(phys::RigidBody* body) override;

    ElementInstance* getInstance() const;
    Element* getElement() const { return mElement; }
    void setElement(Element* element) { mElement = element; }

private:
    Element* mElement = nullptr;
};

}  // namespace ksys::chm
