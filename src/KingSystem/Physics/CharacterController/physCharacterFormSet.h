#pragma once

#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

class hkpShape;

namespace ksys::phys {

class Shape;

/// The shapes that a character can switch between.
// TODO: incomplete
class CharacterFormSet {
    SEAD_RTTI_BASE(CharacterFormSet)
public:
    struct Form {
        const hkpShape* hk_shape;
        Shape* shape;
        bool has_radius;
        bool is_centered;
        bool has_foot_pos;
        f32 radius;
        f32 _18;
        f32 _1c;
        sead::Vector3f foot_pos;
    };
    KSYS_CHECK_SIZE_NX150(Form, 0x30);

    explicit CharacterFormSet(f32 a1);
    virtual ~CharacterFormSet();
    virtual void m4() {}
    virtual bool m5() const;
    virtual void m6() {}
    virtual const sead::Vector3f& m7() const { return sead::Vector3f::zero; }

    // 0x0000007100f66d34
    void updateFormInfo(s32 idx);

    s32 getNumForms() const { return mForms.size(); }
    const Form& getForm(s32 idx) const { return mForms[idx]; }

private:
    sead::Buffer<Form> mForms;
    f32 _18;
};
KSYS_CHECK_SIZE_NX150(CharacterFormSet, 0x20);

}  // namespace ksys::phys
