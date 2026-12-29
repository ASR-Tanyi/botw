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
    void m10() override { mBoneKey.getKey().reset(); }

protected:
    const char* mBoneName = nullptr;
    gsys::BoneAccessKeyEx mBoneKey;
    sead::Matrix34f _68 = sead::Matrix34f::ident;
    s32 _98 = 0;
};
KSYS_CHECK_SIZE_NX150(ModelBindInfo, 0xa0);

}  // namespace ksys::act
