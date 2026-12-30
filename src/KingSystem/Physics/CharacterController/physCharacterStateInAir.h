#pragma once

#include <Havok/Physics2012/Utilities/CharacterControl/StateMachine/InAir/hkpCharacterStateInAir.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class CharacterStateInAir : public hkpCharacterStateInAir {
public:
    HK_DECLARE_CLASS_ALLOCATOR(CharacterStateInAir)

    CharacterStateInAir(sead::Vector3f* velocity, const sead::Vector3f* gravity_dir);
    ~CharacterStateInAir() override;

    void change(hkpCharacterContext& context, const hkpCharacterInput& input,
                hkpCharacterOutput& output) override;
    void update(hkpCharacterContext& context, const hkpCharacterInput& input,
                hkpCharacterOutput& output) override;

    f32 _18 = 0.0;
    f32 _1c = 1.0;
    bool _20 = false;
    f32 _24 = 1.0;
    sead::Vector3f* mVelocity;
    const sead::Vector3f* mGravityDir;
    s32 _38 = 0;
};
KSYS_CHECK_SIZE_NX150(CharacterStateInAir, 0x40);

}  // namespace ksys::phys
