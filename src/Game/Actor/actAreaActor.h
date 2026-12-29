#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/physDefines.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace ksys::phys {
class CollisionInfo;
class ContactPointInfo;
class MaterialMask;
class RigidBody;
}  // namespace ksys::phys

namespace uking::act {

/// An actor that consists of a sensor body.
class AreaActor : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(AreaActor, ksys::act::Actor)
public:
    explicit AreaActor(const CreateArg& arg);
    ~AreaActor() override = default;

    static ksys::phys::CollisionInfo*
    getCollisionInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static ksys::phys::ContactPointInfo*
    getContactPointInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Makes the actor set up its body again.
    void requestSetUpMaybe();
    void applyMaterialMask(const ksys::phys::MaterialMask& mask);
    void setCharacterStandingOnEnabled(bool enabled);
    bool isCharacterStandingOnEnabled();
    /// Gets the body of the actor or, if the shape is Hull, a body of an AreaCol linked actor.
    ksys::phys::RigidBody* getColBody();
    ksys::phys::RigidBody* getBody();
    /// Checks whether another actor has requested a contact layer to be enabled for the area.
    static bool isContactLayerRequested(const ksys::act::ActorLinkConstDataAccess& accessor);

    void onEnterCalcInit() override;
    void m66() override;
    void preCalc() override;
    void postCalc() override;
    int getCalcTiming() override { return 0; }

    /// Notifies the actors that have an AreaCol link to this area.
    virtual void notifyAreaColLinkedActors() {}
    virtual void setUpColBody(ksys::phys::RigidBody* body);
    virtual void setUpMaterialMask();
    /// Enables the layers that the collision and contact point information should be collected for.
    virtual void setUpContactLayers();
    virtual ksys::phys::ContactLayer getContactLayer();
    virtual ksys::phys::Material getMaterial();

protected:
    enum class Shape : u8 {
        Sphere,
        Box,
        Capsule,
        Cylinder,
        /// Uses the body of a linked actor.
        Hull,
        Invalid,
    };

    enum class MtxType : u8 {
        Static = 0,
        /// Relative to the home matrix of the actor that is linked with a SensorBlind link.
        FollowLinkedActor = 1,
        FollowFieldBody = 2,
        _3 = 3,
        Invalid = 4,
    };

    enum class SetUpState : u8 {
        NotDone = 0,
        Done = 1,
        Invalid = 2,
    };

    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;
    PreDeletePrepareResult prepareForPreDelete_() override;
    void onJobPush2_(ksys::act::JobType type) override;
    bool shouldInit_() override;
    void preDelete2_(const PreDeleteArg& arg) override;

    using ApplyMaterialMaskFn = void (AreaActor::*)(const ksys::phys::MaterialMask& mask);

    bool isAnythingInArea() const;
    void initPhysics(sead::Heap* heap);
    void initMtx();
    /// Gets the current matrix of the area, taking the followed actor into account.
    void getFollowedTransform(sead::Matrix34f* mtx);
    Shape getShape() const;

    void setSphereMaterialMask(const ksys::phys::MaterialMask& mask);
    void setCapsuleMaterialMask(const ksys::phys::MaterialMask& mask);
    void setCylinderMaterialMask(const ksys::phys::MaterialMask& mask);
    void setPolytopeMaterialMask(const ksys::phys::MaterialMask& mask);

    /* 0x840 */ ksys::phys::RigidBody* mBody = nullptr;
    /* 0x848 */ ksys::phys::CollisionInfo* mCollisionInfo = nullptr;
    /* 0x850 */ ksys::phys::ContactPointInfo* mContactPointInfo = nullptr;
    /* 0x858 */ ksys::act::BaseProcLink _858;
    /* 0x868 */ sead::Vector3f mShapeScale = sead::Vector3f::ones;
    /* 0x878 */ ApplyMaterialMaskFn mApplyMaterialMaskFn = nullptr;
    /* 0x888 */ Shape mShape = Shape::Invalid;
    /* 0x889 */ MtxType mMtxType = MtxType::Invalid;
    /* 0x88a */ SetUpState mSetUpState = SetUpState::Invalid;
    /* 0x88b */ u8 _88b = 0;
    /* 0x88c */ bool mIsContactLayerRequested = false;
    /* 0x88d */ sead::BitFlag8 mDebugDrawFlags;
};
KSYS_CHECK_SIZE_NX150(AreaActor, 0x890);

}  // namespace uking::act
