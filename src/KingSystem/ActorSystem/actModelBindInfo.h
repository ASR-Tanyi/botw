#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;

/// Binds an actor to the model of another actor or to one of its bones.
class ModelBindInfo : public ActorBind {
    SEAD_RTTI_OVERRIDE(ModelBindInfo, ActorBind)
public:
    ModelBindInfo();

    bool update(Actor* actor) override;
    bool updateAfterWorldMatrix(Actor* actor) override;
    /// Makes sure that the bone is searched again.
    void m10(const BaseProcLink& link) override { mBoneKey.getKey().reset(); }

    void setBone(const sead::SafeString& bone_name) {
        mBoneName = bone_name.cstr();
        mBoneKey.getKey().reset();
    }
    void setOffsetMtx(const sead::Vector3f& rotate, const sead::Vector3f& translate) {
        mOffsetMtx.makeRT(rotate, translate);
    }

protected:
    const char* mBoneName = nullptr;
    gsys::BoneAccessKeyEx mBoneKey;
    sead::Matrix34f mOffsetMtx = sead::Matrix34f::ident;
    s32 _98 = 0;
};
KSYS_CHECK_SIZE_NX150(ModelBindInfo, 0xa0);

}  // namespace ksys::act
