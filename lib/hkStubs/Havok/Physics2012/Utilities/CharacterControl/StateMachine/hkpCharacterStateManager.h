#pragma once

#include <Havok/Common/Base/hkBase.h>
#include <Havok/Physics2012/Utilities/CharacterControl/StateMachine/hkpCharacterState.h>

class hkpCharacterStateManager : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterStateManager)

    hkpCharacterStateManager();
    ~hkpCharacterStateManager() override;

    void registerState(hkpCharacterState* state, hkpCharacterStateType slot);
    hkpCharacterState* getState(hkpCharacterStateType state) const;

private:
    hkpCharacterState* m_registeredState[HK_CHARACTER_MAX_STATE_ID];
};
