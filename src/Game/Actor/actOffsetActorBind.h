#pragma once

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActorBind.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Binds an actor to another actor (or to one of its rigid bodies) with an offset.
class OffsetActorBind : public ksys::act::ActorBind {
public:
    OffsetActorBind();

    bool update(ksys::act::Actor* actor) override;
    bool updateAfterWorldMatrix(ksys::act::Actor* actor) override { return false; }

private:
    /* 0x28 */ sead::Matrix34f mOffset = sead::Matrix34f::ident;
    /// Used instead of the model of the bound actor if it is set.
    /* 0x58 */ ksys::act::BaseProcLink mBodyActor;
    /// The main body is used if this is empty.
    /* 0x68 */ sead::SafeString mBodyName = sead::SafeString::cEmptyString;
};
KSYS_CHECK_SIZE_NX150(OffsetActorBind, 0x78);

}  // namespace uking::act
