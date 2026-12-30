#pragma once

#include <Havok/Physics2012/Utilities/CharacterControl/StateMachine/hkpCharacterState.h>
#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class CharacterStateFlying : public hkpCharacterState {
public:
    HK_DECLARE_CLASS_ALLOCATOR(CharacterStateFlying)

    CharacterStateFlying();
    ~CharacterStateFlying() override;

    hkpCharacterStateType getType() const override;
    void change(hkpCharacterContext& context, const hkpCharacterInput& input,
                hkpCharacterOutput& output) override;
    void update(hkpCharacterContext& context, const hkpCharacterInput& input,
                hkpCharacterOutput& output) override;

    f32 mSpeed = 0.0;
};
KSYS_CHECK_SIZE_NX150(CharacterStateFlying, 0x10);

}  // namespace ksys::phys
