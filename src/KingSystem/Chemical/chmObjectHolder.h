#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

namespace ksys::act {
class Chemical;
}

namespace ksys::chm {

/// Implemented by the owner of a chemical object.
class ObjectHolder {
    SEAD_RTTI_BASE(ObjectHolder)
public:
    virtual ~ObjectHolder() { ; }
    virtual void getMtx(sead::Matrix34f* mtx, const act::Chemical* object) const {}
    virtual const sead::Vector3f& getPosition() const { return sead::Vector3f::zero; }
    virtual const sead::Vector3f& m4() const { return sead::Vector3f::zero; }
    virtual void m5() {}
    virtual void onStateUpdated(act::Chemical* object) {}
    virtual void onUpdated() {}
    virtual void onRemovedFromWorld() {}
    virtual void m9(s32 x) {}
    virtual void m10() {}
    virtual const sead::SafeString& getName() const { return sead::SafeString::cEmptyString; }
    /// Appends debug information to the string.
    virtual void m12(sead::BufferedSafeString* str) const {}
    virtual bool m13() const { return false; }
    virtual bool m14() const { return false; }
    virtual bool m15() const { return false; }
    virtual bool isAddedToWorld() const { return false; }
    virtual bool m17() const { return false; }
    virtual bool m18() const { return false; }
    virtual bool m19() const { return false; }
    virtual bool m20() const { return true; }
    virtual f32 getMass() const { return 1.0f; }
    virtual f32 m22() const { return 1.0f; }
    virtual f32 getRigidBodyMass() const { return 1.0f; }
    virtual f32 getVolume() const { return 1.0f; }
    virtual void setMass(f32 mass) {}
    virtual bool m26() const { return false; }
    virtual bool m27(const act::Chemical* other) const { return true; }
    virtual f32 m28(const sead::Vector3f& direction) const { return 1.0f; }
    virtual bool m29() const { return true; }
    virtual void onOffensiveChanged(bool changed) {}
    virtual bool m31() { return false; }
    virtual void onFireRemoved() {}
    virtual bool m33() { return false; }
    virtual bool m34() const { return true; }
};

}  // namespace ksys::chm
