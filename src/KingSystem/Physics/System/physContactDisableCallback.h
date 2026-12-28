#pragma once

#include <prim/seadBitFlag.h>
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace ksys::phys {

/// Disables contacts with certain kinds of bodies.
class ContactDisableCallback : public ContactPointInfo::ContactCallback {
public:
    bool invoke(ContactPointInfo::ShouldDisableContact* disable,
                const ContactPointInfo::Event& event) override;

private:
    sead::BitFlag8 mFlags;
};

}  // namespace ksys::phys
