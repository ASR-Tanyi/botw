#pragma once

#include <Havok/Physics2012/Utilities/CharacterControl/StateMachine/hkpCharacterState.h>

class hkpCharacterStateInAir : public hkpCharacterState {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterStateInAir)

    hkpCharacterStateInAir();

    hkpCharacterStateType getType() const override;
    void update(hkpCharacterContext& context, const hkpCharacterInput& input,
                hkpCharacterOutput& output) override;
    void change(hkpCharacterContext& context, const hkpCharacterInput& input,
                hkpCharacterOutput& output) override;

    void setGain(hkReal newGain);
    void setSpeed(hkReal newSpeed);
    void setMaxLinearAcceleration(hkReal newMaxLinearAcceleration);

protected:
    hkReal m_gain;
    hkReal m_airSpeed;
    hkReal m_maxLinearAcceleration;
};
