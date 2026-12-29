#pragma once

#include "Game/Actor/actBeamBase.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::act {

class Beam : public BeamBase {
    SEAD_RTTI_OVERRIDE(Beam, BeamBase)
public:
    static ksys::act::BaseProc* construct(const CreateArg& arg, sead::Heap* heap);

    explicit Beam(const CreateArg& arg) : BeamBase(arg) {}
    ~Beam() override { ; }

    void onEnterCalcInit() override;
    void postCalc() override;
    void updateMtxFromPhysics() override;
    void getFrontPos(sead::Vector3f* pos) override;

private:
    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;

    /* 0xc88 */ ksys::phys::RigidBody* mBody = nullptr;
    /* 0xc90 */ ksys::phys::RigidBody* mAtkBody = nullptr;
};
KSYS_CHECK_SIZE_NX150(Beam, 0xc98);

}  // namespace uking::act
