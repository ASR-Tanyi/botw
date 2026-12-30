#include "KingSystem/Chemical/chmBody.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Chemical/chmBodyUtil.h"
#include "KingSystem/Chemical/chmSystem.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyFromShape.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physUserTag.h"
#include "KingSystem/World/worldChemicalFarObj.h"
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

inline void Body::initCommon(s32 idx, const IRoot* root, act::Actor* actor) {
    mActor = actor;
    mRoot = root;
    mIdx = idx;
    mScale = mActor ? mActor->getScale() : sead::Vector3f::ones;
    _3c.setDirect(~0x100000);
    _2bc = -1;
    if (mActor && act::hasTag(mActor, act::tags::Arrow))
        mFlags.set(0x4000);
}

inline void Body::copyRigids(const sead::ObjArray<Rigid>& rigids, s32 num, sead::Heap* heap) {
    if (num <= 0)
        return;

    mRigids.tryAllocBuffer(num, heap);
    s32 i = 0;
    for (auto& rigid : mRigids) {
        rigid = *rigids[i];
        ++i;
    }
}

inline void Body::resetRigid(Rigid* rigid) {
    rigid->is_owned = false;
    rigid->has_link_matrix = false;
    rigid->body = nullptr;
    rigid->original_body = nullptr;
    rigid->body_set = nullptr;
    rigid->scale = 1.0f;
    rigid->radius = 1.0f;
}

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

// NON_MATCHING: regalloc
void Body::init(s32 idx, const IRoot* root, phys::InstanceSet* physics, act::Actor* actor,
                sead::Heap* heap) {
    mChemicalMgr = world::Manager::instance()->getChemicalMgr();
    System::notifyDebugMaybe(this);
    initCommon(idx, root, actor);

    sead::FixedObjArray<Rigid, cMaxNumRigids> rigids;

    const s32 num_sets = physics->getNumRigidBodySets();
    const bool has_rigid_name = root->isRigidAttribute2Set(idx);
    const bool has_set_name = root->isRigidAttribute1Set(idx);
    if (root->isRigidAttribute0Set(idx)) {
        if (auto* set = physics->findRigidBodySet("Chemical")) {
            for (s32 i = 0, n = set->getRigidBodies().size(); i < n; ++i)
                addRigid(rigids, set->getRigidBodies()[i], set, physics, actor, heap, false);
        } else if (auto* tgt_set = physics->findRigidBodySet("Tgt")) {
            for (s32 i = 0, n = tgt_set->getRigidBodies().size(); i < n; ++i)
                addRigid(rigids, tgt_set->getRigidBodies()[i], tgt_set, physics, actor, heap, true);
        }
    } else {
        s32 first = 0;
        s32 last = num_sets - 1;
        if (has_set_name) {
            first = physics->findRigidBodySetIdx(root->getRigidSetName(idx));
            last = first;
        }

        s32 num_added = 0;
        if (first >= 0) {
            for (s32 i = first; i <= last; ++i) {
                auto* set = physics->getRigidBodySet(i);
                if (has_rigid_name) {
                    auto* body = set->findBodyByHavokName(root->getRigidName(idx));
                    if (body) {
                        addRigid(rigids, body, set, physics, actor, heap, false);
                        ++num_added;
                    }
                } else {
                    for (s32 j = 0; j < set->getRigidBodies().size(); ++j) {
                        addRigid(rigids, set->getRigidBodies()[j], set, physics, actor, heap,
                                 false);
                        ++num_added;
                    }
                }
            }
        }

        if (root->getRigidSetName(idx) != "Chemical" && physics->findRigidBodySet("Chemical") &&
            num_added == 0) {
            auto* set = physics->findRigidBodySet("Chemical");
            for (s32 i = 0; i < set->getRigidBodies().size(); ++i) {
                addRigid(rigids, set->getRigidBodies()[i], set, physics, actor, heap, false);
                ++num_added;
            }
        }
        if (num_added <= 0) {
            // This was probably used for a debug message.
            [[maybe_unused]] const bool has_name = root->getRigidSetName(idx) != "";
        }
    }

    copyRigids(rigids, rigids.size(), heap);
    init(heap);
}

// NON_MATCHING: the conditions for is_chemical_set are not simplified in the original
void Body::addRigid(sead::ObjArray<Rigid>& rigids, phys::RigidBody* body,
                    phys::RigidBodySet* body_set, phys::InstanceSet* physics, act::Actor* actor,
                    sead::Heap* heap, bool is_target) {
    Rigid* rigid;
    if (!actor) {
        rigid = rigids.emplaceBack();
        rigid->body = body;
        rigid->original_body = body;
        rigid->body_set = nullptr;
        rigid->is_owned = false;
        rigid->has_link_matrix = false;
        rigid->scale = 1.0f;
        rigid->radius = getBodyRadius(body);
    } else {
        const bool is_chemical_set = body_set && !is_target && body_set->getName() == "Chemical";

        rigid = rigids.emplaceBack();
        if (is_chemical_set) {
            rigid->body = body;
            rigid->original_body = body;
            rigid->body_set = body_set;
            rigid->is_owned = false;
            rigid->has_link_matrix = physics->hasLinkMatrix(body);
            rigid->scale = 1.0f;
            rigid->radius = getBodyRadius(body);
        } else {
            resetRigid(rigid);

            bool is_cloned = false;
            if (auto* shape_body = sead::DynamicCast<phys::RigidBodyFromShape>(body)) {
                rigid->body = shape_body->clone(heap, nullptr);
                rigid->original_body = body;
                rigid->body_set = body_set;
                rigid->is_owned = true;
                rigid->has_link_matrix = false;
                rigid->scale = body->getScale();
                if (rigid->body) {
                    if (auto* linked_body = body->getLinkedRigidBody()) {
                        rigid->body->setLinkedRigidBody(linked_body);
                    } else if (!(physics && physics->hasLinkMatrix(body)) &&
                               actor->getProfile() != "MapConstPassive" &&
                               actor->getProfile() != "MapConstActive") {
                        if (auto* controller = actor->getCharacterController())
                            rigid->body->setLinkedRigidBody(controller->getRigidBody());
                        else if (auto* main_body = actor->getMainBody())
                            rigid->body->setLinkedRigidBody(main_body);
                    }
                    rigid->body->setUserTag(body->getUserTag());
                    is_cloned = true;
                }
            }

            if (!is_cloned) {
                resetRigid(rigid);
                rigids.erase(rigids.size() - 1);
                return;
            }
        }
    }

    if (rigid && rigid->body) {
        rigid->body->changeMotionType(phys::MotionType::Keyframed);
        rigid->body->setContactLayer(phys::ContactLayer::SensorChemical);
    }
}

void Body::init(sead::Heap* heap) {
    updateMass(false);
    if (mActor && mMass == 0.0f)
        mMass = 1.0f;

    mObject.allocStateBuffer(heap);
    mObject.init(&mRoot->getShape(mIdx), this);

    if (mActor) {
        mObject._c.change(0x2000000, act::hasTag(mActor, act::tags::Arrow));
        mObject._c.change(0x80000, act::hasTag(mActor, act::tags::Unk_0x2BC52291));

        if (mActor && world::ChemicalFarObj::isFarObjActor(mActor->getName())) {
            auto* placement_mgr = map::PlacementMgr::instance();
            if (placement_mgr && placement_mgr->mPlacementActors && mActor->getMapObject()) {
                const auto& data = placement_mgr->mPlacementActors
                                       ->mActorData[mActor->getMapObject()->getActorDataIdx()];
                _10 = data._f0 ? data._f0->_10 : nullptr;
            }
        }
    }

    auto* mgr = mChemicalMgr;
    for (auto& rigid : mRigids) {
        setObjectBodyGroupHandler(rigid.body, &mObject, mgr);
        rigid.body->setContactPointInfo(mgr->getObjectContactPoints());
    }

    updatePosition();
    mEffects = new (heap) xlink::ChemicalEffects;
    initEffectFlags(&mObject);
}

void Body::initForRigidBody(s32 idx, const IRoot* root, phys::RigidBody* body, act::Actor* actor,
                            sead::Heap* heap, world::ChemicalMgr* mgr) {
    mChemicalMgr = mgr ? mgr : world::Manager::instance()->getChemicalMgr();
    System::notifyDebugMaybe(this);
    initCommon(idx, root, actor);

    sead::FixedObjArray<Rigid, cMaxNumRigids> rigids;
    addRigid(rigids, body, nullptr, nullptr, actor, heap, false);
    copyRigids(rigids, 1, heap);
    init(heap);
}

void Body::updateMass([[maybe_unused]] bool x) {
    mMass = 0.0f;
    mVolume = 0.0f;

    if (!mActor) {
        mMass = 15.0f;
        mVolume = mRigids(0).body->getVolume();
    } else {
        phys::RigidBody* body = nullptr;
        if (auto* controller = mActor->getCharacterController()) {
            body = controller->getRigidBody();
        } else {
            body = mActor->getMainBody();
            if (!body) {
                mRoot->isRigidAttribute3Set(mIdx);
                mRoot->isRigidAttribute9Set(mIdx);
            }
        }

        f32 mass = 1.0f;
        f32 volume = 1.0f;
        if (body) {
            mass = body->getMass();
            volume = body->getVolume();
        }

        if (mRigids.size() > 0) {
            for (auto& rigid : mRigids) {
                auto* rigid_body = rigid.body;
                if (!rigid_body)
                    continue;
                if (mRoot->isRigidAttribute3Set(mIdx))
                    mVolume += rigid_body->getVolume();
                if (mRoot->isRigidAttribute9Set(mIdx))
                    mMass = mass;
            }
        } else {
            mMass = mass;
            mVolume = volume;
        }

        if (!mRoot->isRigidAttribute3Set(mIdx)) {
            mVolume = mRoot->isRigidAttribute15Set(mIdx) ?
                          volume :
                          mRoot->getRigidVolume(mIdx) * (mScale.x * mScale.y * mScale.z);
        }

        if (!mRoot->isRigidAttribute9Set(mIdx)) {
            if (mRoot->isRigidAttribute10Set(mIdx)) {
                mMass = mass * mVolume / volume;
            } else {
                mMass = mRoot->getRigidMass(mIdx) * (mScale.x * mScale.y * mScale.z);
                _290 = mRoot->getRigidMass(mIdx);
            }
        }

        if (mVolume == 0.0f)
            mVolume = mMass * 0.001f;
    }

    _290 = mMass;
    if (!mRoot->isRigidAttribute9Set(mIdx) && !mRoot->isRigidAttribute10Set(mIdx))
        _290 = mRoot->getRigidMass(mIdx);

    if (mRigids.size() > 0) {
        for (auto& rigid : mRigids) {
            if (rigid.body)
                rigid.body->getAabbInLocal(&rigid.aabb);
        }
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

void Body::initEffectFlags(act::Chemical* object) {
    const bool burnout = mActor && act::isMetamorBurnout(mActor);
    mEffectFlags.setDirect(0xffffffff);
    mEffectFlags.change(1, object->isIgnitable());
    mEffectFlags.change(0x80000, object->isIgnitable());
    mEffectFlags.change(0x400, object->isIgnitable());
    mEffectFlags.change(2, object->isIgnitable() && !burnout);
    const bool no_burnout = !burnout;
    mEffectFlags.change(4, object->isIgnitable() && !no_burnout);
    mEffectFlags.change(0x40, object->hasMaterialAttribute(0x10));
    mEffectFlags.change(0x80, object->hasMaterialAttribute(0x10));
    mEffectFlags.change(8, object->isConductiveMaybe());
    mEffectFlags.change(0x800, object->isConductiveMaybe());
    mEffectFlags.change(0x1000, object->isConductiveMaybe());
    mEffectFlags.change(0x2000, object->isConductiveMaybe());
    mEffectFlags.change(0x4000, object->hasMaterialAttribute(0x8000));
    mEffectFlags.change(0x10, object->hasMaterialAttribute(0x80040));
    mEffectFlags.change(0x20, object->hasMaterialAttribute(0x80040));
    mEffectFlags.change(0x8000, object->isConductiveMaybe());
    mEffectFlags.change(0x10000, object->isConductiveMaybe());
    mEffectFlags.change(0x20000, object->isConductiveMaybe());
    mEffectFlags.change(0x40000, object->isConductiveMaybe());
    mEffectFlags.change(0x100, object->hasMaterialAttribute(0x10000));
    mEffectFlags.change(0x200, object->isIgnitable());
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

act::Chemical* Body::sub_7100E3B79C() {
    if (!mActor || !mActor->m48())
        return nullptr;
    return mActor->m48()->getChemicalStuff();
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

void Body::getMtx(sead::Matrix34f* mtx, const act::Chemical* object) const {
    if (mRigids.size() > 0) {
        if (auto* body = mRigids(0).body) {
            body->getTransform(mtx);
            sead::Matrix34f center_mtx;
            center_mtx.makeT(body->getCenterOfMassInLocal());
            *mtx = *mtx * center_mtx;
        }
    } else if (mActor) {
        mtx->makeST({1, 1, 1}, mActor->getMtx().getTranslation());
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
