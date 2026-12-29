#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {
class ActorBind;
}

namespace uking::act {

/// An actor that is attached to a bone of another actor.
class ActorOption : public DynamicActor {
    SEAD_RTTI_OVERRIDE(ActorOption, DynamicActor)
public:
    static ksys::act::BaseProc* construct(const CreateArg& arg, sead::Heap* heap);
    /// Returns a dummy link if the actor is not an ActorOption.
    // 0x0000007100000610
    static ksys::act::BaseProcLink&
    getParentLink(const ksys::act::ActorLinkConstDataAccess& accessor);

    explicit ActorOption(const CreateArg& arg);

    // 0x00000071000003f4
    void attachToBone(ksys::act::Actor* parent, const sead::SafeString& bone_name,
                      const sead::Vector3f& translate, const sead::Vector3f& rotate);

    ksys::act::Actor* m31() override;
    ksys::act::Actor* m48() override;
    bool shouldUnload(void* x) override;

private:
    struct DamageInfo {
        ksys::act::BaseProcLink link;
        sead::Matrix34f mtx = sead::Matrix34f::ident;
        sead::Vector3f _40 = sead::Vector3f::zero;
        sead::Vector3f _4c = sead::Vector3f::zero;
        f32 _58 = 0.0f;
        bool _5c = false;
        bool _5d = false;
    };
    KSYS_CHECK_SIZE_NX150(DamageInfo, 0x60);

    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;
    void preDelete2_(const PreDeleteArg& arg) override;

    /* 0xb90 */ ksys::act::BaseProcLink mParentLink;
    /* 0xba0 */ DamageInfo* mDamageInfo = nullptr;
    /* 0xba8 */ ksys::act::ActorBind* mModelBind = nullptr;
};
KSYS_CHECK_SIZE_NX150(ActorOption, 0xbb0);

}  // namespace uking::act
