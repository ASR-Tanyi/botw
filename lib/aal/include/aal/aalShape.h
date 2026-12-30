#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

namespace aal {

class Listener;

// TODO: incomplete, this should derive from NamedObj
class Shape {
public:
    explicit Shape(const sead::SafeString& name);
    virtual ~Shape();
    virtual void setObjName(const sead::SafeString& name);
    SEAD_RTTI_BASE(Shape)
public:
    virtual bool setShapeParam(const sead::Vector3f& pos, const sead::Vector3f& vector,
                               f32 radius) = 0;
    virtual void calcPosition(const sead::Vector3f& pos, sead::Vector3f* out) const = 0;
    virtual void setRadius(f32 radius) = 0;
    virtual f32 getRadius() const = 0;
    virtual void setVector(const sead::Vector3f& vector) = 0;
    virtual const sead::Vector3f& getVector() const = 0;
    virtual void setUp(const sead::Vector3f& up);
    virtual const sead::Vector3f& getUp() const;

    void destroy();
    void setPosition(const sead::Vector3f& pos);
    void setRotate(const sead::Matrix34f& mtx);
    void setRotate(const sead::Vector3f& rotate);

    // TODO: rename
    void resetFlag1() { mFlags.reset(1); }
    void resetFlag2() { mFlags.reset(2); }

private:
    u8 _8[0x94 - 0x8];
    /* 0x94 */ sead::BitFlag8 mFlags;
};

}  // namespace aal
