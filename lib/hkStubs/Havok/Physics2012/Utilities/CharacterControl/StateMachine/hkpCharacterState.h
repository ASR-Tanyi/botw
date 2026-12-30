#pragma once

#include <Havok/Common/Base/hkBase.h>

class hkpCharacterContext;
struct hkpCharacterInput;
struct hkpCharacterOutput;

enum hkpCharacterStateType {
    HK_CHARACTER_ON_GROUND = 0,
    HK_CHARACTER_JUMPING,
    HK_CHARACTER_IN_AIR,
    HK_CHARACTER_CLIMBING,
    HK_CHARACTER_FLYING,

    HK_CHARACTER_USER_STATE_0,
    HK_CHARACTER_USER_STATE_1,
    HK_CHARACTER_USER_STATE_2,
    HK_CHARACTER_USER_STATE_3,
    HK_CHARACTER_USER_STATE_4,
    HK_CHARACTER_USER_STATE_5,

    HK_CHARACTER_MAX_STATE_ID,
};

class hkpCharacterState : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCharacterState)

    virtual hkpCharacterStateType getType() const = 0;
    virtual void enterState(hkpCharacterContext& context, hkpCharacterStateType prevState,
                            const hkpCharacterInput& input, hkpCharacterOutput& output);
    virtual void leaveState(hkpCharacterContext& context, hkpCharacterStateType nextState,
                            const hkpCharacterInput& input, hkpCharacterOutput& output);
    virtual void update(hkpCharacterContext& context, const hkpCharacterInput& input,
                        hkpCharacterOutput& output) = 0;
    virtual void change(hkpCharacterContext& context, const hkpCharacterInput& input,
                        hkpCharacterOutput& output) = 0;
};
