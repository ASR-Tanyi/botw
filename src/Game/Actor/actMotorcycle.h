#pragma once

#include "Game/Actor/actDynamicActor.h"

namespace uking::act {

// TODO: incomplete
class Motorcycle : public DynamicActor {
    SEAD_RTTI_OVERRIDE(Motorcycle, DynamicActor)
public:
    explicit Motorcycle(const CreateArg& arg);
    ~Motorcycle() override;

    void showMaybe();
    void fadeOutEngineSound();
    void resetSounds();
    void setRigidBodiesFixed();
    void setRigidBodiesDynamic();
    bool isFellOverMaybe();

    bool isFixed() const { return mFlags.isOn(0x100000); }

private:
    /* 0xb90 */ u8 _b90[0xf88 - 0xb90];
    /* 0xf88 */ sead::BitFlag<u64> mFlags;
};

// 0x00000071002c802c
bool isMotorcycleFromAccess(const ksys::act::ActorLinkConstDataAccess& accessor);
// 0x00000071002c8444
bool getMotorcycleLinearVelocityFromAccess(const ksys::act::ActorLinkConstDataAccess& accessor,
                                           sead::Vector3f* velocity);
// 0x00000071002c8548
bool isMotorcycleHitByGiantOrGolemFromAccess(const ksys::act::ActorLinkConstDataAccess& accessor);
// 0x00000071002c8330
bool getMotorcycleVec1178AndFlagFromAccessMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                                sead::Vector3f* vec);

}  // namespace uking::act
