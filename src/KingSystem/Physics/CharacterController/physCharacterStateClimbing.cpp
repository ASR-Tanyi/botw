#include "KingSystem/Physics/CharacterController/physCharacterStateClimbing.h"

namespace ksys::phys {

CharacterStateClimbing::CharacterStateClimbing() = default;

CharacterStateClimbing::~CharacterStateClimbing() = default;

hkpCharacterStateType CharacterStateClimbing::getType() const {
    return HK_CHARACTER_CLIMBING;
}

void CharacterStateClimbing::change(hkpCharacterContext& context, const hkpCharacterInput& input,
                                    hkpCharacterOutput& output) {}

void CharacterStateClimbing::update(hkpCharacterContext& context, const hkpCharacterInput& input,
                                    hkpCharacterOutput& output) {}

}  // namespace ksys::phys
