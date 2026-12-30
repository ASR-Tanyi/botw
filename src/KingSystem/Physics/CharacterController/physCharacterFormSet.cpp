#include "KingSystem/Physics/CharacterController/physCharacterFormSet.h"
#include <Havok/Physics2012/Collide/Shape/hkpShape.h>
#include "KingSystem/Physics/RigidBody/Shape/physCapsuleShape.h"
#include "KingSystem/Physics/RigidBody/Shape/physCharacterPrismShape.h"
#include "KingSystem/Physics/RigidBody/Shape/physShape.h"
#include "KingSystem/Physics/RigidBody/Shape/physSphereShape.h"
#include "KingSystem/Physics/System/physCharacterControllerParam.h"

namespace ksys::phys {

CharacterFormSet::CharacterFormSet(f32 a1) : _18(a1) {}

CharacterFormSet::~CharacterFormSet() {
    for (s32 i = 0; i < mForms.size(); ++i) {
        if (mForms[i].shape) {
            delete mForms[i].shape;
            mForms[i].shape = nullptr;
        }
    }
    mForms.freeBuffer();
}

bool CharacterFormSet::m5() const {
    return mForms[0].hk_shape->getType() == hkcdShapeType::LIST;
}

void CharacterFormSet::allocForms(s32 num, sead::Heap* heap) {
    mForms.tryAllocBuffer(num, heap);
}

bool CharacterFormSet::init(ICharacterControllerParam* param, sead::Heap* heap) {
    allocForms(param->getNumForms(), heap);

    bool created = false;
    for (s32 i = 0; i < mForms.size(); ++i) {
        auto& form = mForms[i];
        form.shape = param->createShape(i, heap);
        if (form.shape) {
            form.hk_shape = form.shape->getHavokShapeConst();
            updateFormInfo(i);
            created = true;
        }
    }
    return created;
}

// NON_MATCHING: the original stores foot_pos.y before foot_pos.x
void CharacterFormSet::updateFormInfo(s32 idx) {
    auto& form = mForms[idx];
    auto* shape = form.shape;
    form.has_radius = false;
    form.is_centered = false;
    form.has_foot_pos = false;
    form.radius = 0;
    form._18 = _18;
    form.foot_pos = {0, 0, 0};

    if (shape->getType() == ShapeType::Capsule) {
        if (auto* capsule = sead::DynamicCast<CapsuleShape>(shape)) {
            sead::Vector3f a, b;
            capsule->getVertices(&a, &b);

            const f32 dx = a.x - b.x;
            const f32 dz = a.z - b.z;
            if (dx * dx + dz * dz < sead::Mathf::epsilon()) {
                form.has_radius = true;
                form.radius = capsule->getRadius();
                form._18 = capsule->getRadius();
                if (a.x == 0 && a.z == 0 && b.x == 0 && b.z == 0)
                    form.is_centered = true;
            }

            form.has_foot_pos = true;
            form.foot_pos = b.y < a.y ? b : a;
            form.foot_pos.y -= capsule->getRadius();
        }
    } else if (shape->getType() == ShapeType::Sphere) {
        if (auto* sphere = sead::DynamicCast<SphereShape>(shape)) {
            form.has_radius = true;
            form.radius = sphere->mRadius;
            if (sphere->mTranslate.x == 0 && sphere->mTranslate.z == 0)
                form.is_centered = true;
            form._18 = sphere->mRadius;
            form.has_foot_pos = true;
            form.foot_pos = sphere->mTranslate;
            form.foot_pos.y -= sphere->mRadius;
        }
    } else {
        if (auto* prism = sead::DynamicCast<CharacterPrismShape>(shape)) {
            const sead::Vector3f offset = prism->getOffset();
            form.has_radius = true;
            form.radius = prism->getRadius();
            if (offset.x == 0 && offset.z == 0)
                form.is_centered = true;
            form.has_foot_pos = true;
            form._18 = prism->getRing0Distance();
            form._1c = prism->getRing1Distance();
            form.foot_pos += offset;
        }
    }
}

}  // namespace ksys::phys
