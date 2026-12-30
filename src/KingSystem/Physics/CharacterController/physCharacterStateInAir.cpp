#include "KingSystem/Physics/CharacterController/physCharacterStateInAir.h"
#include <Havok/Physics2012/Utilities/CharacterControl/StateMachine/hkpCharacterContext.h>
#include <cmath>
#include "KingSystem/Physics/physConversions.h"

namespace ksys::phys {

CharacterStateInAir::CharacterStateInAir(sead::Vector3f* velocity,
                                         const sead::Vector3f* gravity_dir)
    : mVelocity(velocity), mGravityDir(gravity_dir) {}

CharacterStateInAir::~CharacterStateInAir() = default;

void CharacterStateInAir::change(hkpCharacterContext& context, const hkpCharacterInput& input,
                                 hkpCharacterOutput& output) {
    const auto normal = toVec3(input.m_surfaceInfo.m_surfaceNormal);
    const sead::Vector3f up = -*mGravityDir;
    const f32 dot = up.dot(normal);
    [[maybe_unused]] const f32 angle = std::atan2(normal.cross(up).length(), dot);

    if (input.m_surfaceInfo.m_supportedState != hkpSurfaceInfo::SUPPORTED)
        return;

    if (_20 || mGravityDir->dot(*mVelocity) > 0.0f) {
        context.setState(HK_CHARACTER_ON_GROUND, input, output);
        mVelocity->set(0, 0, 0);
    }
}

}  // namespace ksys::phys
