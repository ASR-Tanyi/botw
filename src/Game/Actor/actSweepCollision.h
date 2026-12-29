#pragma once

#include "Game/Actor/actAreaActor.h"

namespace uking::act {

/// A ground body that detects the player.
class SweepCollision : public AreaActor {
    SEAD_RTTI_OVERRIDE(SweepCollision, AreaActor)
public:
    static ksys::act::BaseProc* construct(const CreateArg& arg, sead::Heap* heap);

    explicit SweepCollision(const CreateArg& arg) : AreaActor(arg) {}
    ~SweepCollision() override = default;

    void setUpContactLayers() override;
    ksys::phys::ContactLayer getContactLayer() override;
};
KSYS_CHECK_SIZE_NX150(SweepCollision, 0x890);

}  // namespace uking::act
