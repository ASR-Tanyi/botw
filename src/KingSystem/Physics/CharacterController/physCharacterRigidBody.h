#pragma once

#include <Havok/Physics2012/Utilities/CharacterControl/CharacterRigidBody/hkpCharacterRigidBody.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

// TODO: incomplete
class CharacterRigidBody : public hkpCharacterRigidBody {
public:
    f32 _88;
    f32 _8c;
};
KSYS_CHECK_SIZE_NX150(CharacterRigidBody, 0x90);

}  // namespace ksys::phys
