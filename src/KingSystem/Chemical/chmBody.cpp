#include "KingSystem/Chemical/chmBody.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Chemical/chmBodyUtil.h"
#include "KingSystem/Chemical/chmSystem.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physUserTag.h"
#include "KingSystem/World/worldChemicalMgr.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/XLink/xlinkChemicalEffects.h"

namespace ksys::chm {

static const sead::SafeString sEmptyName = "";

namespace {

/// Information about the actor that emitted an effect.
struct EffectUserData {
    u8 _0[8];
    /* 0x08 */ act::Actor* actor;
    /* 0x10 */ act::Chemical* object;
    u8 _18[0x24 - 0x18];
    /* 0x24 */ sead::BitFlag32 flags;
};

// TODO: this should be in xlink2.
struct EffectEvent : xlink2::Event {
    u8 _a0[0x190 - sizeof(xlink2::Event)];
    /* 0x190 */ EffectUserData* user_data;
};

EffectUserData* getEffectUserData(xlink::ChemicalEffects* effects, s32 idx) {
    if (!effects->isActive(idx))
        return nullptr;
    return static_cast<EffectEvent*>(effects->handles[idx].elink.getEvent())->user_data;
}

}  // namespace

Body::Body() = default;

Body::~Body() {
    System::notifyDebugMaybe(this);
    finalize(false);

    for (auto& rigid : mRigids) {
        auto* body = rigid.body;
        if (body && rigid.is_owned) {
            if (body->isAddedToWorld())
                body->removeFromWorldImmediatelyAndResetLinks();
            delete body;
            rigid.body = nullptr;
        }
    }
    mRigids.freeBuffer();

    if (mEffects) {
        for (s32 i = 0; i < xlink::ChemicalEffects::cNumEffects; ++i) {
            if (auto* data = getEffectUserData(mEffects, i)) {
                data->actor = nullptr;
                data->object = nullptr;
            }
        }
        delete mEffects;
        mEffects = nullptr;
    }

    world::Manager::instance()->getChemicalMgr()->removeObject(&mObject);
}

bool Body::finalize(bool immediately) {
    System::notifyDebugMaybe(this);

    if (mEffects)
        mEffects->fade();

    bool removed = true;
    for (auto& rigid : mRigids) {
        auto* body = rigid.body;
        if (immediately)
            body->removeFromWorldImmediatelyAndResetLinks();
        else
            body->removeFromWorldAndResetLinks();
        removed &= !body->isAddedToWorld();
    }

    if (!removed)
        return false;
    return mObject.finalize();
}

inline bool Body::isEffectActive(s32 idx) const {
    if (!mEffects)
        return false;
    if ((1 << idx) & mEffects->mask)
        return true;
    return mActor && mEffects->isActive(idx);
}

void Body::onRemovedFromWorld() {
    for (auto& rigid : mRigids) {
        auto* body = rigid.body;
        if (body && rigid.is_owned) {
            if (body->isAddedToWorld() || !body->isRemovingBodyFromWorld())
                body->removeFromWorld();
        }
    }

    for (s32 i = 0; i < xlink::ChemicalEffects::cNumEffects; ++i) {
        if (isEffectActive(i))
            stopEffect(i, false);
    }
    _2d4 = 0;
    _38 = 0;
}

void Body::stopEffects() {
    for (s32 i = 0; i < xlink::ChemicalEffects::cNumEffects; ++i) {
        if (isEffectActive(i))
            stopEffect(i, false);
    }
}

void Body::updatePosition() {
    if (mRigids.size() > 0) {
        auto* body = mRigids(0).body;
        if (!body) {
            mPosition = sead::Vector3f::zero;
            return;
        }

        sead::Vector3f center;
        getBodyCenter(&center, body);
        mPosition = center;
        if (mObject.getWorld() && mObject.getWorld()->isDebugTargetMaybe(&mObject))
            System::notifyDebugMaybe(this);
    } else if (mActor) {
        mPosition = mActor->getMtx().getTranslation();
    } else {
        mPosition = sead::Vector3f::zero;
    }

    if (mRigids.size() > 0) {
        if (auto* body = mRigids(0).body) {
            auto* linked_body = body->getLinkedRigidBody();
            if (linked_body)
                mVelocity = linked_body->getLinearVelocity();
            else
                mVelocity = body->getLinearVelocity();
            return;
        }
    }
    mVelocity.set(0, 0, 0);
}

void Body::setUserTag(phys::UserTag* tag) {
    for (auto& rigid : mRigids) {
        if (rigid.is_owned && rigid.body)
            rigid.body->setUserTag(tag);
    }
}

void Body::moveEffectsFrom(Body* other) {
    if (other->mFlags.isOff(0x800))
        mFlags.reset(0x800);
    else
        mFlags.set(0x800);
    mEffects->moveFrom(other->mEffects);

    for (s32 i = 0; i < xlink::ChemicalEffects::cNumEffects; ++i) {
        if (auto* data = getEffectUserData(mEffects, i)) {
            data->actor = mActor;
            data->object = &mObject;
            data->flags.set(8);
        }
    }
}

void Body::m5() {
    if (mFlags.isOn(2))
        mFlags.set(4);

    if (mActor && mActor->sub_71011D8F44()) {
        mFlags.set(2);
        if (mObject.getWorld()->sub_7100D9D520())
            mActor->sub_71011D8F44();
    } else {
        mFlags.reset(2);
    }

    sub_7100E3B87C();
    updatePosition();
    _2bc = -1;
    sub_7100E3BE78();
}

void Body::onUpdated() {
    updateEffects();
}

void Body::resetLinkedRigidBodies() {
    mFlags.set(0x2000);
    for (auto& rigid : mRigids)
        rigid.body->resetLinkedRigidBody();
}

// NON_MATCHING: store order
void Body::getMtx(sead::Matrix34f* mtx, const act::Chemical* object) const {
    if (mRigids.size() > 0) {
        if (auto* body = mRigids(0).body) {
            body->getTransform(mtx);
            sead::Matrix34f center_mtx;
            center_mtx.makeT(body->getCenterOfMassInLocal());
            *mtx = *mtx * center_mtx;
        }
    } else if (mActor) {
        sead::Vector3f pos;
        mActor->getMtx().getTranslation(pos);
        mtx->makeT(pos);
    } else {
        *mtx = sead::Matrix34f(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
}

void Body::setMass(f32 mass) {
    mMass = mass;
}

f32 Body::getRigidBodyMass() const {
    if (mActor) {
        if (auto* body = mActor->getMainBody())
            return body->getMass();
    }
    return 1.0f;
}

bool Body::m20() const {
    return mFlags.isOff(0x30);
}

inline phys::SystemGroupHandler* Body::getGroupHandler() const {
    if (!mActor)
        return nullptr;
    return mActor->getPhysics()->getGroupHandler(phys::ContactLayerType::Entity);
}

bool Body::m26() const {
    const auto* actor = mActor;
    const auto& pos = getPosition();
    phys::SystemGroupHandler* handler = nullptr;
    if (actor)
        handler = mActor->getPhysics()->getGroupHandler(phys::ContactLayerType::Entity);
    return isUnderRoof(pos, handler);
}

bool Body::m27(const act::Chemical* other) const {
    if (!other)
        return false;

    phys::SystemGroupHandler* handler = nullptr;
    if (auto* holder = other->getHolder()) {
        if (auto* body = sead::DynamicCast<Body>(holder))
            handler = body->getGroupHandler();
    }
    return !isOccluded(getPosition(), other, other->getPositionMaybe(), handler, false);
}

f32 Body::m28(const sead::Vector3f& direction) const {
    f32 area = 0.0f;
    for (auto& rigid : mRigids)
        area += calcProjectedArea(rigid.body, direction, &rigid.aabb);
    return area;
}

bool Body::m29() const {
    return !mRoot->isRigidAttribute16Set(mIdx);
}

const sead::SafeString& Body::getName() const {
    return mActor ? mActor->getName() : sEmptyName;
}

void Body::m12(sead::BufferedSafeString* str) const {
    if (!mActor) {
        str->appendWithFormat("(FarObj)");
        return;
    }

    const s32 num_rigids = mRigids.size();
    const char* name = mActor->getName().cstr();
    if (num_rigids > 0) {
        str->appendWithFormat(
            "%s (%d: %s, %s) %s", name, mRigids.size(),
            mRigids(0).body_set ? mRigids(0).body_set->getName().cstr() : "(null)",
            mRigids(0).original_body ? mRigids(0).original_body->getHkBodyName().cstr() : "(null)",
            mRigids(0).is_owned ? "[Chm剛体生成]" : "");
    } else {
        str->appendWithFormat("%s (no rigid)", name);
    }
}

bool Body::m13() const {
    return mFlags.isOn(0x100);
}

bool Body::m14() const {
    return mFlags.isOn(2);
}

bool Body::isAddedToWorld() const {
    if (mRigids.size() < 1)
        return false;

    for (auto& rigid : mRigids) {
        auto* body = rigid.body;
        if (body && !body->isAddedToWorld() && !body->isAddingBodyToWorld())
            return false;
    }
    return true;
}

bool Body::m17() const {
    return mActor && mActor->isSleep();
}

bool Body::m15() const {
    return mActor && mActor->getActorFlags2().isOn(act::Actor::ActorFlag2::_40);
}

bool Body::m18() const {
    for (auto& rigid : mRigids) {
        if (!rigid.body)
            continue;

        switch (rigid.body->getContactLayer()) {
        case phys::ContactLayer::SensorHitOnlyInDoor:
        case phys::ContactLayer::SensorNoHit:
            return true;
        default:
            return false;
        }
    }
    return true;
}

bool Body::m19() const {
    return false;
}

bool Body::m31() {
    if (mObject.getC0() != act::Chemical::Burn || !mActor)
        return false;

    if (mActor->getName() == "FireWoodFromBundle") {
        mObject.sub_7100D90B78();
        return true;
    }
    return false;
}

// NON_MATCHING: regalloc
void Body::onFireRemoved() {
    if (isEffectActive(0))
        stopEffect(0, false);
    if (isEffectActive(0x13))
        stopEffect(0x13, false);
    if (mEffects && (mEffects->_8 == 0x13 || mEffects->_8 == 0) && isEffectActive(0x14))
        stopEffect(0x14, false);
}

bool Body::m33() {
    return mActor &&
           (mActor->getName() == "Weapon_Lsword_035" || mActor->getName() == "Weapon_Spear_035" ||
            mActor->getName() == "Weapon_Sword_035");
}

bool Body::m34() const {
    if (mFlags.isOn(0x10000) || _3c.isOff(1))
        return true;
    const s32 idx = mIdx;
    if (!mRoot->isRigidAttribute6Or14Set(idx) && _3c.isOff(0x100000))
        return true;
    return mFlags.isOn(0x8000);
}

// NON_MATCHING: a branch is replaced with a select
void Body::m9(s32 x) {
    for (auto& rigid : mRigids) {
        auto* body = rigid.body;
        if (!body || body->getContactLayer() == phys::ContactLayer::SensorNoHit)
            continue;
        if (!body->isAddedToWorld())
            continue;

        sead::Color4f wire_color(0.5f, 0.5f, 0.5f, 0.1f);
        sead::Color4f color(0, 0, 0, 1);

        if (mObject._b8 & 4)
            color = sead::Color4f(1.0f, mObject.mVoltage > 0.0f ? 0.7f : 0.0f, 0.0f, 1.0f);
        else if (mObject.mVoltage > 0.0f)
            color = sead::Color4f(1.0f, 1.0f, 0.0f, 1.0f);

        if (mObject._bc.isOn(0x300))
            wire_color = sead::Color4f(1.0f, 1.0f, 1.0f, 1.0f);

        body->setColor(color, &wire_color, true);
    }
}

}  // namespace ksys::chm
