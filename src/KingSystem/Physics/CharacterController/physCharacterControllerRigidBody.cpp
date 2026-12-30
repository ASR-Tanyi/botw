#include "KingSystem/Physics/CharacterController/physCharacterControllerRigidBody.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/CharacterController/physCharacterFormSet.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Physics/physMaterialMask.h"

namespace ksys::phys {

CharacterControllerRigidBody::CharacterControllerRigidBody(CharacterController* controller,
                                                           hkpRigidBody* hk_body, sead::Heap* heap,
                                                           const sead::SafeString& name)
    : RigidBody(Type::CharacterController, ContactLayerType::Entity, hk_body, name, heap, true),
      mController(controller) {
    setNoCharStandingOn(true);
}

CharacterControllerRigidBody::~CharacterControllerRigidBody() = default;

u32 CharacterControllerRigidBody::getCollisionMasks(RigidBody::CollisionMasks* masks,
                                                    const u32* shape_key,
                                                    const sead::Vector3f& contact_point) {
    masks->ignored_layers = getIgnoredLayers().getDirect();
    masks->collision_filter_info = getCollisionFilterInfo();
    const MaterialMask material_mask{u32(Material::CharControl)};
    masks->material_mask = material_mask.getRawData();
    return 0;
}

void CharacterControllerRigidBody::sub_7100F6391C(void* contact) {
    mController->sub_7100F62790(contact);
}

// NON_MATCHING: branching when the scale is updated
bool CharacterControllerRigidBody::setTimeFactor(float value) {
    const f32 time_factor = System::instance()->getTimeFactor();
    const f32 old_scale = mController->getTimeScaleMaybe();
    f32 scale;
    bool changed = true;

    if (mController->isUsingSystemTimeFactor()) {
        scale = 1.0f;
        const bool is_default_scale = old_scale == 1.0f;
        if (time_factor != 0.0f && !is_default_scale) {
            const f32 inv_scale = 1.0f / old_scale;
            sead::Vector3f velocity;
            mController->getLinearVelocity(&velocity);
            velocity = velocity * inv_scale;
            mController->setLinearVelocity(velocity);
        } else {
            changed = old_scale != 1.0f && time_factor != 0.0f;
        }
    } else {
        scale = time_factor == 0.0f ? 1.0f : 1.0f / time_factor;
        const f32 diff = scale - old_scale;
        changed = !(diff >= -sead::Mathf::epsilon() && diff <= sead::Mathf::epsilon());
    }

    if (changed) {
        mController->setTimeScaleMaybe(scale);
        mController->sub_7100F5EF30(scale);
    }
    return RigidBody::setTimeFactor(time_factor);
}

float CharacterControllerRigidBody::getVolume() {
    return mController ? mController->getVolume() : 1.0f;
}

const hkpShape* CharacterControllerRigidBody::getNewHavokShape_() {
    const s32 form_idx = mController->getFormIdxMaybe();
    auto* form_set = mController->getFormSet();
    form_set->updateFormInfo(form_idx);
    mController->updateFormFlags();
    return form_set->getForm(form_idx).hk_shape;
}

}  // namespace ksys::phys
