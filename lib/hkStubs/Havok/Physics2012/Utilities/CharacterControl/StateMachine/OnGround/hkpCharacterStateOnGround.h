#pragma once

#include <Havok/Physics2012/Utilities/CharacterControl/StateMachine/hkpCharacterState.h>

class hkpCharacterStateOnGround : public hkpCharacterState {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterStateOnGround)

    hkpCharacterStateOnGround();

    hkpCharacterStateType getType() const override;
    void update(hkpCharacterContext& context, const hkpCharacterInput& input,
                hkpCharacterOutput& output) override;
    void change(hkpCharacterContext& context, const hkpCharacterInput& input,
                hkpCharacterOutput& output) override;

    void setGain(hkReal newGain);
    void setSpeed(hkReal newSpeed);
    void setMaxLinearAcceleration(hkReal newMaxLinearAcceleration);
    void setDisableHorizontalProjection(hkBool newDisableHorizontalProjection);

protected:
    hkReal m_gain;
    hkReal m_walkSpeed;
    hkReal m_maxLinearAcceleration;
    hkBool m_killVelocityOnLaunch;
    hkBool m_limitVerticalVelocity;
    hkBool m_disableHorizontalProjection;
};
