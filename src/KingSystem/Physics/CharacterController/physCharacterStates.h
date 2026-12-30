#pragma once

#include <Havok/Physics2012/Utilities/CharacterControl/StateMachine/InAir/hkpCharacterStateInAir.h>
#include <Havok/Physics2012/Utilities/CharacterControl/StateMachine/OnGround/hkpCharacterStateOnGround.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class CharacterControllerContactListener;

// TODO: incomplete
class CharacterStateOnGround : public hkpCharacterStateOnGround {
public:
    // 0x0000007100f68f38
    f32* sub_7100F68F38();
    void set50(bool on) { _50 = on; }

    void* _20;
    u8 _28[0x50 - 0x28];
    bool _50;
    s32 _54;
    f32 _58;
    f32 _5c;
    u8 _60[0x94 - 0x60];
    s32 _94;
    u8 _98[0xa8 - 0x98];
    CharacterControllerContactListener* mContactListener;
    bool _b0;
};
KSYS_CHECK_SIZE_NX150(CharacterStateOnGround, 0xb8);

// TODO: incomplete
class CharacterStateInAir : public hkpCharacterStateInAir {
public:
    f32 _18;
    f32 _1c;
    bool _20;
    f32 _24;
    void* _28;
    void* _30;
    s32 _38;
};
KSYS_CHECK_SIZE_NX150(CharacterStateInAir, 0x40);

// TODO: incomplete
class CharacterStateFlying : public hkpCharacterState {
public:
    f32 mSpeed;
};
KSYS_CHECK_SIZE_NX150(CharacterStateFlying, 0x10);

}  // namespace ksys::phys
