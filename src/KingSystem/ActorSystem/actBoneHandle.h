#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBoneHandleBase.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Overrides the transform of a bone.
class BoneHandle : public BoneHandleBase {
public:
    BoneHandle();

    /// Does nothing if the handle is currently bound to a model.
    void setName(const sead::SafeString& name);

    void applyMaybe(gsys::Model* model) override;
    bool search(gsys::Model* model) override;
    gsys::BoneAccessKey* getKey() override;

    gsys::BoneAccessKey getBoneKey() const { return mKey.getKey(); }
    const sead::Matrix34f& getMtx() const { return mMtx; }
    void setMtx(const sead::Matrix34f& mtx) { mMtx = mtx; }

protected:
    sead::SafeString mName = sead::SafeString::cEmptyString;
    gsys::BoneAccessKeyEx mKey;
    sead::Matrix34f mMtx = sead::Matrix34f::ident;
    sead::Vector3f mScale = sead::Vector3f::ones;
};
KSYS_CHECK_SIZE_NX150(BoneHandle, 0xa8);

}  // namespace ksys::act
