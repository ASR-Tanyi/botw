#include "KingSystem/Physics/CharacterController/physCharacterStateFlying.h"
#include <Havok/Physics2012/Utilities/CharacterControl/StateMachine/hkpCharacterContext.h>
#include "KingSystem/Physics/physConversions.h"

namespace ksys::phys {

CharacterStateFlying::CharacterStateFlying() = default;

CharacterStateFlying::~CharacterStateFlying() = default;

hkpCharacterStateType CharacterStateFlying::getType() const {
    return HK_CHARACTER_FLYING;
}

void CharacterStateFlying::change(hkpCharacterContext& context, const hkpCharacterInput& input,
                                  hkpCharacterOutput& output) {}

void CharacterStateFlying::update(hkpCharacterContext& context, const hkpCharacterInput& input,
                                  hkpCharacterOutput& output) {
    loadFromVec3(&output.m_velocity, toVec3(input.m_forward) * -(mSpeed * input.m_inputUD));
}

}  // namespace ksys::phys
