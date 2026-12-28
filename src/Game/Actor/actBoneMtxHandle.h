#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBoneHandleBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Sets the world matrix of a bone.
class BoneMtxHandle : public ksys::act::BoneHandleBase {
public:
    BoneMtxHandle();
    ~BoneMtxHandle() override;

    /// Does nothing if the handle is currently bound to a model.
    void setName(const sead::SafeString& name);
    void setMtx(const sead::Matrix34f& mtx) { mMtx = mtx; }
    void setEnabledMaybe(bool enabled) { _98 = enabled; }

    // 0x000000710074300c
    void applyMaybe(gsys::Model* model) override;
    bool search(gsys::Model* model) override;
    gsys::BoneAccessKey* getKey() override;

protected:
    /* 0x20 */ sead::Matrix34f mMtx = sead::Matrix33f::ident;
    /* 0x50 */ sead::SafeString mName;
    /* 0x60 */ gsys::BoneAccessKeyEx mKey;
    /* 0x98 */ bool _98 = false;
};
KSYS_CHECK_SIZE_NX150(BoneMtxHandle, 0xa0);

}  // namespace uking::act
