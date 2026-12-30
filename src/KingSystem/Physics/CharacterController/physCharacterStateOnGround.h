#pragma once

#include <Havok/Physics2012/Utilities/CharacterControl/StateMachine/OnGround/hkpCharacterStateOnGround.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class CharacterControllerContactListener;

// TODO: figure out what this is
class CharacterStateOnGroundBase {
public:
    virtual ~CharacterStateOnGroundBase() = default;

    f32 _8 = 1.0;
    f32 _c;
    f32 _10[4]{};
    f32 _20 = 1.0;
};

class CharacterStateOnGround : public hkpCharacterStateOnGround, public CharacterStateOnGroundBase {
    SEAD_RTTI_BASE(CharacterStateOnGround)
public:
    HK_DECLARE_CLASS_ALLOCATOR(CharacterStateOnGround)

    struct Param1 {
        f32 _0 = 50.0;
        f32 _4 = 1.0;
        f32 _8 = 0.05;
        f32 _c = 7.0;
        f32 _10 = 0.05;
        f32 _14 = 0.8;
    };

    struct Param2 {
        f32 _0 = 50.0;
        f32 _4 = 80.0;
        f32 _8 = 5.5;
        f32 _c = 0.15;
    };

    explicit CharacterStateOnGround(s32 a1);
    ~CharacterStateOnGround() override;

    void enterState(hkpCharacterContext& context, hkpCharacterStateType prev_state,
                    const hkpCharacterInput& input, hkpCharacterOutput& output) override;
    void leaveState(hkpCharacterContext& context, hkpCharacterStateType next_state,
                    const hkpCharacterInput& input, hkpCharacterOutput& output) override;
    // 0x0000007100f67cfc
    void update(hkpCharacterContext& context, const hkpCharacterInput& input,
                hkpCharacterOutput& output) override;
    void change(hkpCharacterContext& context, const hkpCharacterInput& input,
                hkpCharacterOutput& output) override;
    virtual void m12() {}

    Param1& getParam1();
    Param2& getParam2();
    void set50(bool on) { _50 = on; }

    sead::Vector3f _44 = sead::Vector3f::zero;
    bool _50 = false;
    s32 _54 = 0;
    f32 _58 = 1.0;
    Param1 mParam1;
    Param2 mParam2;
    f32 _84 = 0.0;
    bool _88 = false;
    s32 _8c;
    f32 _90 = 0.0;
    s32 _94 = 0;
    bool _98 = false;
    f32 _9c = 0.0;
    f32 _a0 = 0.0;
    CharacterControllerContactListener* mContactListener = nullptr;
    bool _b0 = false;
    void* _b8;
};
KSYS_CHECK_SIZE_NX150(CharacterStateOnGround, 0xc0);

}  // namespace ksys::phys
