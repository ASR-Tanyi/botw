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
// TODO: incomplete
class AreaActor : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(AreaActor, ksys::act::Actor)
public:
    explicit AreaActor(const CreateArg& arg);
    ~AreaActor() override;

    static ksys::phys::CollisionInfo*
    getCollisionInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);
    static ksys::phys::ContactPointInfo*
    getContactPointInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Makes the actor set up its body again.
    void requestSetUpMaybe();
    void applyMaterialMask(const ksys::phys::MaterialMask& mask);
    void setCharacterStandingOnEnabled(bool enabled);
    bool isCharacterStandingOnEnabled();
    ksys::phys::RigidBody* getColBody();

    int getCalcTiming() override;

    virtual void notifyAreaColLinkedActors();
    virtual void setUpColBody(ksys::phys::RigidBody* body);
    virtual void setUpMaterialMask();
    /// Enables the layers that the collision and contact point information should be collected for.
    virtual void setUpContactLayers();
    virtual ksys::phys::ContactLayer getContactLayer();
    virtual void* m153();

protected:
    bool shouldInit_() override;
    void preDelete2_(const PreDeleteArg& arg) override;

    using ApplyMaterialMaskFn = void (AreaActor::*)(const ksys::phys::MaterialMask& mask);

    u8 getShape() const;

    /* 0x840 */ ksys::phys::RigidBody* mBody = nullptr;
    /* 0x848 */ ksys::phys::CollisionInfo* mCollisionInfo = nullptr;
    /* 0x850 */ ksys::phys::ContactPointInfo* mContactPointInfo = nullptr;
    /* 0x858 */ ksys::act::BaseProcLink _858;
    /* 0x868 */ sead::Vector3f mShapeScale = sead::Vector3f::ones;
    /* 0x878 */ ApplyMaterialMaskFn mApplyMaterialMaskFn = nullptr;
    /* 0x888 */ u8 mShape = 0;
    /* 0x889 */ u8 _889 = 0;
    /* 0x88a */ u8 mSetUpStateMaybe = 5;
    /* 0x88b */ u8 _88b = 4;
    /* 0x88c */ bool _88c = false;
    /* 0x88d */ bool mShouldDrawMaybe = false;
};
KSYS_CHECK_SIZE_NX150(AreaActor, 0x890);

}  // namespace uking::act
