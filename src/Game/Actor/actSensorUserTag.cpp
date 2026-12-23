#include "Game/Actor/actSensorUserTag.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

AtkSensor::AtkSensor(ksys::act::Actor* actor) : PhysicsUserTag(actor) {}

void AtkSensor::setAttackParams(s32 type, s32 impact, s32 power, s32 a4, f32 a5, s32 a6, s32 a7,
                                s32 a8, bool a9, s32 a10, s32 a11) {
    mType = type;
    mImpact = impact;
    mPower = power;
    _28 = a4;
    _2c = a5;
    _30 = a6;
    _34 = a7;
    _38 = a8;
    _3c = a10;
    _40 = a11;
    _48 = a9;
}

}  // namespace uking::act
