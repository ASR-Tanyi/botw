#pragma once

#include <Havok/Common/Base/Types/Physics/hkStepInfo.h>
#include <Havok/Common/Base/hkBase.h>
#include <Havok/Physics2012/Utilities/CharacterControl/StateMachine/hkpCharacterState.h>
#include <Havok/Physics2012/Utilities/CharacterControl/hkpSurfaceInfo.h>

class hkpCharacterStateManager;

struct hkpCharacterInput {
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterInput)

    hkReal m_inputLR;
    hkReal m_inputUD;
    hkBool m_wantJump;
    hkVector4 m_up;
    hkVector4 m_forward;
    hkBool m_atLadder;
    hkpSurfaceInfo m_surfaceInfo;
    hkStepInfo m_stepInfo;
    hkVector4 m_position;
    hkVector4 m_velocity;
    hkVector4 m_characterGravity;
};

struct hkpCharacterOutput {
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterOutput)

    hkVector4 m_velocity;
    hkVector4 m_inputVelocity;
};

class hkpCharacterContext : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterContext)

    enum CharacterType {
        HK_CHARACTER_PROXY = 0,
        HK_CHARACTER_RIGIDBODY = 1,
    };

    hkpCharacterContext(const hkpCharacterStateManager* manager,
                        hkpCharacterStateType initialState);
    ~hkpCharacterContext() override;

    hkpCharacterStateType getState() const;
    void setState(hkpCharacterStateType state, const hkpCharacterInput& input,
                  hkpCharacterOutput& output);

    void setFilterParameters(hkReal gain, hkReal maxLinearSpeed, hkReal maxLinearAcceleration);
    void setCharacterType(CharacterType newCharacterType);
    const hkVector4& getPreviousSurfaceVelocity();

    void update(const hkpCharacterInput& input, hkpCharacterOutput& output);

private:
    // TODO: incomplete
    CharacterType m_characterType;
    const hkpCharacterStateManager* m_stateManager;
    hkpCharacterStateType m_currentState;
    hkpCharacterStateType m_previousState;
};
