#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace ksys::phys {

class RigidBody;

class Constraint {
    SEAD_RTTI_BASE(Constraint)

public:
    // FIXME: types
    Constraint();
    virtual ~Constraint();

    /// No-op if instance is null.
    static void destroy(Constraint* instance);

    // 0x0000007100f6abd8
    RigidBody* getBody(s32 idx) const;
    s32 getTypeMaybe() const { return _10; }

private:
    u8 _8[0x10 - 0x8];
    s32 _10;
};

}  // namespace ksys::phys
