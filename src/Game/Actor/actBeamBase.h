#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <limits>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>
#include "Game/Actor/actDynamicActor.h"

namespace aal {
class ShapeSegment;
}

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

/// A beam that is shot by another actor.
class BeamBase : public DynamicActor {
    SEAD_RTTI_OVERRIDE(BeamBase, DynamicActor)
public:
    explicit BeamBase(const CreateArg& arg);
    ~BeamBase() override;

    // region Accessors for other systems
    static void setSource(const ksys::act::ActorLinkConstDataAccess& accessor,
                          ksys::act::Actor* source, const sead::SafeString& bone_name);
    static void setLength(const ksys::act::ActorLinkConstDataAccess& accessor, f32 length);
    static void requestCollisionGroupSyncMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static s32 getBeamLevel(const ksys::act::ActorLinkConstDataAccess& accessor);
    // endregion

    ksys::act::Actor* m48() override;
    bool shouldUnload(void* x) override { return false; }
    void onEnterCalcInit() override;
    void preCalc() override;
    void postCalc() override;
    void updateMtxFromPhysics() override;

    virtual void updateFromSource();
    virtual void setTailPos(const sead::Vector3f& pos);
    virtual void getFrontPos(sead::Vector3f* pos) { mMtx.getTranslation(*pos); }
    virtual void m166() {}

    // 0x00000071000029cc
    void emitTailEffects();
    // 0x0000007100002bf8
    void fadeLinks();
    /// Makes the beam ignore the bodies of its owner.
    void setOwnerAndCollisionGroup(ksys::act::Actor* owner);
    void updateTailPosFromSource();
    void updateTailEffect();
    /// @param bone_name The bone that the beam comes from
    void setSource(ksys::act::Actor* source, const sead::SafeString& bone_name);
    void setSource(ksys::act::Actor* source, const sead::SafeString& bone_name,
                   const sead::Vector3f& offset);

protected:
    /// A bone of an actor.
    struct ActorBone {
        void reset() {
            link.reset();
            key.getKey().reset();
        }

        void set(ksys::act::Actor* actor, const sead::SafeString& bone_name) {
            link.acquire(actor, false);
            if (actor->getModel())
                key.search(actor->getModel(), bone_name);
        }

        ksys::act::BaseProcLink link;
        gsys::BoneAccessKeyEx key;
    };
    KSYS_CHECK_SIZE_NX150(ActorBone, 0x48);

    /// The thing that the beam comes from.
    struct Source {
        sead::CriticalSection cs;
        ActorBone bone;
        sead::Vector3f offset = sead::Vector3f::zero;
        f32 length = std::numeric_limits<f32>::max();
    };
    KSYS_CHECK_SIZE_NX150(Source, 0x98);

    enum class BeamFlag {
        SyncCollisionGroup = 1,
    };

    void onEnterDelete_() override;
    void onEnterSleep_() override;
    // 0x000000710000262c
    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;
    void onPreDeleteStart_(PrepareArg& arg) override;
    // 0x0000007100002754
    void preDelete2_(const PreDeleteArg& arg) override;

    // 0x0000007100003140
    void updateTailEffect(const sead::Vector3f& front_pos, const sead::Vector3f& tail_pos);
    /// @return false if the source actor does not exist.
    bool calcSourceMtx(sead::Matrix34f* mtx);
    void syncCollisionGroupWithOwner();

    /* 0xb90 */ Source mSource;
    /* 0xc28 */ ksys::act::BaseProcLink mOwnerLink;
    /* 0xc38 */ ksys::act::BaseProcLink mAttackerLink;
    /* 0xc48 */ xlink2::HandleELink mTailELink;
    /* 0xc58 */ xlink2::HandleSLink mTailSLink;
    /* 0xc68 */ sead::Vector3f mTailPos = sead::Vector3f::zero;
    /* 0xc78 */ aal::ShapeSegment* mSoundShape = nullptr;
    /* 0xc80 */ f32 mEffectScale = 1.0f;
    /* 0xc84 */ sead::TypedBitFlag<BeamFlag, sead::Atomic<u32>> mBeamFlags;
};
KSYS_CHECK_SIZE_NX150(BeamBase, 0xc88);

}  // namespace uking::act
