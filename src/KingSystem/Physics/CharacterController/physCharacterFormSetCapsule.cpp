#include "KingSystem/Physics/CharacterController/physCharacterFormSetCapsule.h"
#include <Havok/Physics2012/Collide/Shape/Convex/Capsule/hkpCapsuleShape.h>
#include "KingSystem/Physics/physConversions.h"

namespace ksys::phys {

CharacterFormSetCapsule* CharacterFormSetCapsule::make(const CreateArg& arg, sead::Heap* heap) {
    auto* set = new (heap) CharacterFormSetCapsule;
    set->allocForms(2, heap);
    for (s32 i = 0; i < 2; ++i) {
        const f32 radius = arg.capsules[i].radius;
        const f32 height = arg.capsules[i].height;
        f32 top = height - radius;
        if (top < radius + 0.01f)
            top = radius + 0.01f;
        const hkVector4f top_vertex(arg.offset.x, arg.offset.y + top, arg.offset.z);
        const hkVector4f bottom_vertex(arg.offset.x, arg.offset.y + radius, arg.offset.z);
        auto* shape = new hkpCapsuleShape(bottom_vertex, top_vertex, radius);
        set->mTops[i].set(0, top, 0);
        set->mBottoms[i].set(0, radius, 0);
        set->mRadii[i] = radius;
        set->mHeights[i] = height;
        set->mForms[i].hk_shape = shape;
    }
    set->mOffset = arg.offset;
    return set;
}

void CharacterFormSetCapsule::releaseHavokShapes() {
    for (s32 i = 0; i < mForms.size(); ++i) {
        delete mForms[i].hk_shape;
        mForms[i].hk_shape = nullptr;
    }
}

CharacterFormSetCapsule::~CharacterFormSetCapsule() = default;

// NON_MATCHING: instruction order
void CharacterFormSetCapsule::setOffset(const sead::Vector3f& offset) {
    mOffset = offset;
    for (s32 i = 0; i < 2; ++i) {
        hkVector4f top, bottom;
        loadFromVec3(&top, mTops[i] + offset);
        loadFromVec3(&bottom, mBottoms[i] + offset);
        auto* shape = static_cast<hkpCapsuleShape*>(const_cast<hkpShape*>(mForms[i].hk_shape));
        shape->setVertex<0>(bottom);
        shape->setVertex<1>(top);
    }
}

}  // namespace ksys::phys
