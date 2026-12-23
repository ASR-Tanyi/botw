#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class BoneHandleBase {
public:
    BoneHandleBase();
    virtual ~BoneHandleBase() { ; }

private:
    u16 _8 = 0;
    void* _10 = nullptr;
    void* _18 = nullptr;
};
KSYS_CHECK_SIZE_NX150(BoneHandleBase, 0x20);

/// Overrides the local transform of a bone.
class BoneHandle : public BoneHandleBase {
public:
    BoneHandle();

    // FIXME: figure out parameters and names
    virtual void m2();
    virtual void m3();
    virtual void m4();

    void setName(const sead::SafeString& name);

    sead::Matrix34f& getMtx() { return mMtx; }
    sead::Vector3f& getScale() { return mScale; }

private:
    sead::SafeString mName = sead::SafeString::cEmptyString;
    gsys::BoneAccessKeyEx mBoneAccessKey;
    sead::Matrix34f mMtx = sead::Matrix34f::ident;
    sead::Vector3f mScale = sead::Vector3f::ones;
};
KSYS_CHECK_SIZE_NX150(BoneHandle, 0xa8);

}  // namespace ksys::act
