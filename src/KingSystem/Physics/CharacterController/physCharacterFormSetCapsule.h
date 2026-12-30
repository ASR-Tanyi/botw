#pragma once

#include <container/seadSafeArray.h>
#include "KingSystem/Physics/CharacterController/physCharacterFormSet.h"

namespace ksys::phys {

/// Contains two capsules (standing and crouching).
class CharacterFormSetCapsule : public CharacterFormSet {
    SEAD_RTTI_OVERRIDE(CharacterFormSetCapsule, CharacterFormSet)
public:
    struct CapsuleArg {
        f32 height;
        f32 radius;
    };

    struct CreateArg {
        CapsuleArg capsules[2];
        sead::Vector3f offset;
    };

    CharacterFormSetCapsule() : CharacterFormSet(0.1f) {}
    ~CharacterFormSetCapsule() override;

    static CharacterFormSetCapsule* make(const CreateArg& arg, sead::Heap* heap);

    void releaseHavokShapes() override;
    void setOffset(const sead::Vector3f& offset) override;
    const sead::Vector3f& getOffset() const override { return mOffset; }

private:
    f32 mRadii[2] = {1.0f, 1.0f};
    f32 mHeights[2] = {2.0f, 1.0f};
    sead::SafeArray<sead::Vector3f, 2> mTops;
    sead::SafeArray<sead::Vector3f, 2> mBottoms;
    sead::Vector3f mOffset;
};
KSYS_CHECK_SIZE_NX150(CharacterFormSetCapsule, 0x68);

}  // namespace ksys::phys
