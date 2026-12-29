#pragma once

#include "Game/Actor/actAreaActor.h"

namespace uking::act {

/// An area that detects bodies. Other actors that are linked to it can request more contact layers.
class Area : public AreaActor {
    SEAD_RTTI_OVERRIDE(Area, AreaActor)
public:
    static ksys::act::BaseProc* construct(const CreateArg& arg, sead::Heap* heap);

    explicit Area(const CreateArg& arg);
    ~Area() override = default;

    bool handleActorMessage(const ksys::Message* message) override;

    void notifyAreaColLinkedActors() override;
    void setUpColBody(ksys::phys::RigidBody* body) override;
    void setUpContactLayers() override;
    ksys::phys::ContactLayer getContactLayer() override;

protected:
    /* 0x890 */ ksys::phys::SensorCollisionMask mReceiverMask{
        ksys::phys::SensorCollisionMask::CustomReceiverTag{}};
};
KSYS_CHECK_SIZE_NX150(Area, 0x898);

}  // namespace uking::act
