#pragma once

#include <prim/seadDelegate.h>
#include "Game/Actor/actAreaActor.h"

namespace uking::act {

/// An invisible wall. By default, it only blocks the player and enemies.
class AirWall : public AreaActor {
    SEAD_RTTI_OVERRIDE(AirWall, AreaActor)
public:
    using ColBodySetup = sead::IDelegate1<ksys::phys::RigidBody*>;
    using MaterialMaskSetup = sead::IDelegate;

    static ksys::act::BaseProc* construct(const CreateArg& arg, sead::Heap* heap);

    explicit AirWall(const CreateArg& arg) : AreaActor(arg) {}

    /// @return null if the actor is null or not an air wall.
    static AirWall* fromActor(ksys::act::Actor* actor) {
        return actor ? sead::DynamicCast<AirWall>(actor) : nullptr;
    }

    ~AirWall() override = default;

    /// @param setup Used for setting the ground hits and the contact layers of the body (can be
    /// null)
    void setColBodySetupOverride(ColBodySetup* setup);
    void setMaterialMaskSetupOverride(MaterialMaskSetup* setup);

    void setUpColBody(ksys::phys::RigidBody* body) override;
    void setUpMaterialMask() override;
    void setUpContactLayers() override;
    ksys::phys::ContactLayer getContactLayer() override;

protected:
    void preDelete2_(const PreDeleteArg& arg) override;

    /* 0x890 */ ColBodySetup* mColBodySetup = nullptr;
    /* 0x898 */ MaterialMaskSetup* mMaterialMaskSetup = nullptr;
};
KSYS_CHECK_SIZE_NX150(AirWall, 0x8a0);

}  // namespace uking::act
