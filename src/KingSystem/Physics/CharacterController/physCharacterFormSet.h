#pragma once

#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

class hkpShape;

namespace ksys::phys {

struct ICharacterControllerParam;
class Shape;

/// The shapes that a character can switch between.
class CharacterFormSet {
    SEAD_RTTI_BASE(CharacterFormSet)
public:
    struct Form {
        const hkpShape* hk_shape = nullptr;
        Shape* shape = nullptr;
        bool has_radius = false;
        bool is_centered = false;
        bool has_foot_pos = false;
        f32 radius = 0;
        f32 _18 = 0;
        f32 _1c = 1;
        sead::Vector3f foot_pos = sead::Vector3f::zero;
    };
    KSYS_CHECK_SIZE_NX150(Form, 0x30);

    explicit CharacterFormSet(f32 a1);
    virtual ~CharacterFormSet();
    virtual void releaseHavokShapes() {}
    virtual bool m5() const;
    virtual void setOffset(const sead::Vector3f& offset) {}
    virtual const sead::Vector3f& getOffset() const { return sead::Vector3f::zero; }

    void allocForms(s32 num, sead::Heap* heap);
    /// @return true if at least one form could be created.
    bool init(ICharacterControllerParam* param, sead::Heap* heap);
    void updateFormInfo(s32 idx);

    s32 getNumForms() const { return mForms.size(); }
    const Form& getForm(s32 idx) const { return mForms[idx]; }

protected:
    sead::Buffer<Form> mForms;
    f32 _18;
};
KSYS_CHECK_SIZE_NX150(CharacterFormSet, 0x20);

}  // namespace ksys::phys
