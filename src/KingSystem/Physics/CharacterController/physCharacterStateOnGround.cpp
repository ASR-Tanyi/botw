#include "KingSystem/Physics/CharacterController/physCharacterStateOnGround.h"
#include <Havok/Physics2012/Utilities/CharacterControl/StateMachine/hkpCharacterContext.h>

namespace ksys::phys {

// NON_MATCHING: instruction order
CharacterStateOnGround::CharacterStateOnGround(s32 a1) : _8c(a1) {}

CharacterStateOnGround::~CharacterStateOnGround() = default;

void CharacterStateOnGround::change(hkpCharacterContext& context, const hkpCharacterInput& input,
                                    hkpCharacterOutput& output) {
    if (!input.m_wantJump && input.m_surfaceInfo.m_supportedState == hkpSurfaceInfo::SUPPORTED)
        return;
    context.setState(HK_CHARACTER_JUMPING, input, output);
}

void CharacterStateOnGround::enterState(hkpCharacterContext& context,
                                        hkpCharacterStateType prev_state,
                                        const hkpCharacterInput& input,
                                        hkpCharacterOutput& output) {}

void CharacterStateOnGround::leaveState(hkpCharacterContext& context,
                                        hkpCharacterStateType next_state,
                                        const hkpCharacterInput& input,
                                        hkpCharacterOutput& output) {
    for (f32& value : _10)
        value = 0.0f;
    _20 = 1.0f;
    _44.set(0, 0, 0);
    _90 = 0.0f;
    _98 = false;
    _9c = -1.0f;
}

CharacterStateOnGround::Param1& CharacterStateOnGround::getParam1() {
    return mParam1;
}

CharacterStateOnGround::Param2& CharacterStateOnGround::getParam2() {
    return mParam2;
}

}  // namespace ksys::phys
