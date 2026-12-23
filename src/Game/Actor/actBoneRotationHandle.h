#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBoneHandleBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Restricts the rotation of a bone to some axes.
class BoneRotationHandle : public ksys::act::BoneHandleBase {
public:
    BoneRotationHandle();
    ~BoneRotationHandle() override;

    // This does nothing.
    void setAxesMaybe(bool x, bool y, bool z);
    /// Does nothing if the handle is currently bound to a model.
    void setName(const sead::SafeString& name);

    bool isBound() const { return mIsBound; }

    void applyMaybe(gsys::Model* model) override;
    bool search(gsys::Model* model) override;
    gsys::BoneAccessKey* getKey() override;

protected:
    bool mHasBaseRotation = false;
    sead::Matrix33f mBaseRotation = sead::Matrix33f::ident;
    sead::BitFlag8 mAxes{0xff};
    sead::SafeString mName;
    gsys::BoneAccessKeyEx mKey;
};
KSYS_CHECK_SIZE_NX150(BoneRotationHandle, 0x98);

}  // namespace uking::act
