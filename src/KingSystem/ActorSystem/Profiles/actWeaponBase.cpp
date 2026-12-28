#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include <prim/seadScopedLock.h>
#include "KingSystem/ActorSystem/Profiles/actOptionalWeapon.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Resource/Actor/resResourceActorLink.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectBow.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectLargeSword.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectNpcEquipment.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSmallSword.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSpear.h"

namespace ksys::act {

// 0x0000007100efd700
bool sub_7100EFD700(Actor* actor);

WeaponBase::WeaponBase(const CreateArg& arg) : Actor(arg) {
    _1c0 = 3;
}

WeaponBase::~WeaponBase() = default;

bool WeaponBase::isParentRidingMaybe() {
    ActorLinkConstDataAccess parent;
    acquireActor(&mParentLink, &parent);
    return parent.isRidingMaybe();
}

template <typename T>
static const sead::SafeString& getPodName_(const T* param) {
    return param->mPodName.ref();
}

const sead::SafeString& WeaponBase::getPodName() const {
    if (isSmallSword())
        return getPodName_(getParam()->getRes().mGParamList->getSmallSword());
    if (isLargeSword())
        return getPodName_(getParam()->getRes().mGParamList->getLargeSword());
    if (isSpear())
        return getPodName_(getParam()->getRes().mGParamList->getSpear());
    return sead::SafeString::cEmptyString;
}

const sead::SafeString& WeaponBase::getQuiverName() const {
    const auto* bow = getParam()->getRes().mGParamList->getBow();
    return bow ? bow->mQuiverName.ref() : sead::SafeString::cEmptyString;
}

OptionalWeapon* WeaponBase::getOptionalWeapon() {
    return sead::DynamicCast<OptionalWeapon>(mOptionalWeaponLink.getProc(nullptr, nullptr));
}

OptionalWeapon* WeaponBase::getOptionalWeaponUnchecked() {
    return sead::DynamicCast<OptionalWeapon>(mOptionalWeaponLink.getProc(nullptr));
}

const sead::SafeString& WeaponBase::getBindNodeName() {
    return isHeldMaybe() ? mEquipNodeName : mHoldNodeName;
}

bool WeaponBase::hasCanPullGiantObjectTag() const {
    return getParam()->getRes().mActorLink->hasTag(tags::CanPullOutGiantObject);
}

inline void WeaponBase::detachOptionalWeapon() {
    if (!mOptionalWeaponLink.hasProc())
        return;
    auto* optional_weapon =
        sead::DynamicCast<OptionalWeapon>(mOptionalWeaponLink.getProc(nullptr, nullptr));
    if (optional_weapon)
        optional_weapon->sub_7100EF1ADC();
    mRequest.data.optional_weapon_link.reset();
}

inline void WeaponBase::detachRequestedOptionalWeapon() {
    if (!mOptionalWeaponLink.hasProc())
        return;
    auto* optional_weapon = sead::DynamicCast<OptionalWeapon>(
        mRequest.data.optional_weapon_link.getProc(nullptr, nullptr));
    if (optional_weapon)
        optional_weapon->sub_7100EF1ADC();
    mRequest.data.optional_weapon_link.reset();
}

bool WeaponBase::requestEquip(s32 slot, Actor* actor, const char* hold_node, const char* equip_node,
                              bool x, bool y) {
    const auto lock = sead::makeScopedLock(mRequest.cs);

    if (!(x && y)) {
        if (mRequest.data.type == RequestType::Equip)
            return false;
        if (mRequest.data._e1 || (!mFlags.isOn(4) && mParentLink.hasProc()))
            return false;
    }

    mRequest.data.parent_link.acquire(actor, false);
    mRequest.data.slot = slot;
    if (x) {
        mRequest.data._e1 = true;
    } else {
        mRequest.data.type = RequestType::Equip;
        if (y)
            mRequest.data._e5 = true;
    }
    mRequest.data.hold_node_name = hold_node;
    mRequest.data.equip_node_name = equip_node;

    // The result is unused: this was probably the condition of a debug message.
    if ((isPodRequired(actor) && !mRequest.data.optional_weapon_link.hasProc() && !(x && y)) ||
        isQuiverRequired(actor)) {
    }
    return true;
}

bool WeaponBase::requestUnequip() {
    const auto lock = sead::makeScopedLock(mRequest.cs);
    mRequest.data.parent_link.reset();
    mRequest.data.slot = -1;
    mRequest.data.type = RequestType::Unequip;
    detachRequestedOptionalWeapon();
    return true;
}

bool WeaponBase::requestDrop(const sead::Vector3f& velocity, bool a2, bool a3,
                             WeaponDropOption* option, bool a5) {
    const auto lock = sead::makeScopedLock(mRequest.cs);
    if (mRequest.data._e5)
        return false;

    mRequest.data.parent_link.reset();
    mRequest.data.slot = -1;
    mRequest.data.type = RequestType::Drop;
    mRequest.data.drop_velocity.set(velocity);
    mRequest.data._e2 = a3;
    mRequest.data._e3 = a5;
    mRequest.data._e4 = a2;
    detachOptionalWeapon();
    return true;
}

bool WeaponBase::requestDropAtPos(const sead::Vector3f& pos, const sead::Vector3f& velocity,
                                  bool a3, bool a4, WeaponDropOption* option, bool a6) {
    const auto lock = sead::makeScopedLock(mRequest.cs);
    if (mRequest.data._e5)
        return false;

    mRequest.data.parent_link.reset();
    mRequest.data.slot = -1;
    mRequest.data.type = RequestType::Drop;
    mRequest.data.drop_velocity.set(velocity);
    mRequest.data._e2 = a4;
    mRequest.data._e3 = a6;
    mRequest.data._e4 = a3;
    detachOptionalWeapon();
    mRequest.data.is_drop_at_pos = true;
    mRequest.data.drop_pos.set(pos);
    return true;
}

bool WeaponBase::requestPorchDrop(const sead::Vector3f& pos, void* a2) {
    const auto lock = sead::makeScopedLock(mRequest.cs);
    mRequest.data.parent_link.reset();
    mRequest.data.slot = -1;
    mRequest.data.type = RequestType::Drop;
    mRequest.data.drop_velocity.set(sead::Vector3f::zero);
    mRequest.data._e2 = false;
    mRequest.data._e3 = false;
    mRequest.data._e4 = false;
    mRequest.data.drop_pos.set(pos);
    mRequest.data.is_porch_drop = true;
    detachOptionalWeapon();
    return true;
}

bool WeaponBase::requestThrowWithRawVelocity(const sead::Vector3f& velocity) {
    const auto lock = sead::makeScopedLock(mRequest.cs);
    mRequest.data.parent_link.reset();
    mRequest.data.slot = -1;
    mRequest.data.type = RequestType::Drop;
    mRequest.data.drop_velocity.set(velocity);
    mRequest.data._e2 = true;
    mRequest.data._e3 = false;
    mRequest.data._e4 = false;
    mRequest.data.is_raw_velocity_throw = true;
    detachOptionalWeapon();
    return true;
}

void WeaponBase::requestPickUpMaybe() {
    const auto lock = sead::makeScopedLock(mRequest.cs);
    mRequest.data.parent_link.reset();
    mRequest.data.slot = -1;
    mRequest.data.type = RequestType::PickUpMaybe;
    detachRequestedOptionalWeapon();
}

void WeaponBase::requestChangeSlotMaybe(s32 slot, Actor* actor, const char* hold_node,
                                        const char* equip_node) {
    const auto lock = sead::makeScopedLock(mRequest.cs);
    mRequest.data.parent_link.acquire(actor, false);
    mRequest.data.slot = slot;
    mRequest.data.hold_node_name = hold_node;
    mRequest.data.equip_node_name = equip_node;
    mRequest.data.type = RequestType::ChangeSlotMaybe;
}

bool WeaponBase::cancelEquipRequestMaybe() {
    if (!m186() || isUnequipRequested())
        return false;
    mRequest.data.type = RequestType::Equip;
    mRequest.data._e5 = false;
    return true;
}

void WeaponBase::detachFromParent() {
    sub_7100EE6AFC();
    mParentLink.reset();
    mOptionalWeaponLink.reset();
    mRequest.data.type = RequestType::None;
}

bool WeaponBase::m201() {
    sub_7100EE6AFC();
    auto* parent = sead::DynamicCast<Actor>(mRequest.data.parent_link.getProc(nullptr, nullptr));
    if (!parent)
        return false;

    mParentLink.acquire(parent, false);
    mSlot = mRequest.data.slot;
    mRequest.data.type = RequestType::None;
    mHoldNodeName = mRequest.data.hold_node_name;
    mEquipNodeName = mRequest.data.equip_node_name;
    mFlags.set(4);
    return true;
}

void WeaponBase::onThrown() {
    mPrevParentLink.operator=(mParentLink);
    setFlag(ActorFlag(0x2c), true);
}

void WeaponBase::onReleased() {
    mPrevParentLink.reset();
}

Actor* WeaponBase::m48() {
    if (hasParent())
        return getParentActor();
    if (mPrevParentLink.hasProc())
        return sead::DynamicCast<Actor>(mPrevParentLink.getProc(nullptr, nullptr));
    return nullptr;
}

bool WeaponBase::areExtraActorsReady() const {
    if (getPodName().isEmpty() && getQuiverName().isEmpty())
        return true;
    if (!mOptionalWeaponHandle.isAllocatedOrFailed())
        return true;
    return mOptionalWeaponHandle.isProcReady() || mOptionalWeaponHandle.hasProcCreationFailed();
}

void WeaponBase::sub_7100EF91B0(bool a, bool b) {
    _ab0 = a;
    if (b) {
        if (auto* optional_weapon = getOptionalWeapon())
            optional_weapon->set94c(a);
    }
}

bool WeaponBase::isMeleeWeapon() const {
    return isSmallSword() || isLargeSword() || isSpear();
}

bool WeaponBase::isSmallSword() const {
    return getProfile() == "WeaponSmallSword";
}

bool WeaponBase::isLargeSword() const {
    return getProfile() == "WeaponLargeSword";
}

// sic: the profile does not exist.
bool WeaponBase::isSpear() const {
    return getProfile() == "WeaponLargeSpear";
}

bool WeaponBase::isShield() const {
    return getProfile() == "WeaponShield";
}

bool WeaponBase::isBow() const {
    return getProfile() == "WeaponBow";
}

bool WeaponBase::isPodRequired(Actor* actor) {
    return sub_7100EFD700(actor) && !getPodName().isEmpty();
}

bool WeaponBase::isQuiverRequired(Actor* actor) {
    return actor && (actor->getProfile() == "Player" || actor->getProfile() == "PauseMenuPlayer") &&
           !getQuiverName().isEmpty();
}

bool WeaponBase::canWakeUp_() {
    if (!Actor::canWakeUp_())
        return false;
    auto* parent = sead::DynamicCast<Actor>(mRequest.data.parent_link.getProc(nullptr, nullptr));
    if (parent && !parent->isCalc())
        return false;
    return true;
}

void WeaponBase::onDeleteRequested_(DeleteReason reason) {
    Actor::onDeleteRequested_(reason);

    if (mOptionalWeaponLink.hasProc()) {
        ActorLinkConstDataAccess optional_weapon;
        acquireActor(&mOptionalWeaponLink, &optional_weapon);
        optional_weapon.deleteLater(DeleteReason::_0);
    }

    auto* child = sead::DynamicCast<Actor>(getConnectedCalcChild());
    if (child && !shouldKeepChildBulletOnDelete(child))
        child->deleteLater(DeleteReason::_0);
}

void WeaponBase::onEnterDelete_() {
    Actor::onEnterDelete_();
}

void WeaponBase::onSleepRequested_(SleepWakeReason reason) {
    Actor::onSleepRequested_(reason);
    if (mOptionalWeaponLink.hasProc()) {
        ActorLinkConstDataAccess optional_weapon;
        acquireActor(&mOptionalWeaponLink, &optional_weapon);
        optional_weapon.sleep(reason);
    }
}

void WeaponBase::onWakeUpRequested_(SleepWakeReason reason) {
    Actor::onWakeUpRequested_(reason);
    setWakeUpState();
    if (mOptionalWeaponLink.hasProc()) {
        ActorLinkConstDataAccess optional_weapon;
        acquireActor(&mOptionalWeaponLink, &optional_weapon);
        optional_weapon.wakeUp(reason);
    }
}

void WeaponBase::onMaxPositionExceeded(phys::RigidBody* body) {
    if (hasParentActor())
        return;
    Actor::onMaxPositionExceeded(body);
}

bool WeaponBase::m86() {
    ActorLinkConstDataAccess parent;
    acquireActor(&mParentLink, &parent);
    return !parent.checkFlag2B() && Actor::m86();
}

void WeaponBase::requestCreateWeaponActor(const char* actor, const sead::Matrix34f& matrix,
                                          f32 scale, sead::Heap* heap,
                                          ksys::act::BaseProcHandle* handle, s32 life,
                                          ksys::act::InstParamPack* params_in, s32 task_lane_id) {
    ksys::act::InstParamPack params;
    if (params_in) {
        params = *params_in;
    }

    ksys::act::ActorCreator::addScale(params, scale);
    params->add(life, "Life");
    params->addMatrix(matrix);
    ksys::act::ActorCreator::instance()->requestCreateActor(actor, heap, handle, &params, nullptr,
                                                            task_lane_id);
}

f32 WeaponBase::getNpcEquipmentScale(Actor* actor, s32 idx) {
    if (!actor)
        return 1.0f;
    const auto* gparam = actor->getParam()->getRes().mGParamList;
    if (!gparam)
        return 1.0f;
    const auto* param = gparam->getNpcEquipment();
    if (!param)
        return 1.0f;

    switch (idx) {
    case 0:
        return param->mScale1.ref();
    case 1:
        return param->mScale2.ref();
    case 2:
        return param->mScale3.ref();
    case 3:
        return param->mScale4.ref();
    default:
        return 1.0f;
    }
}

void WeaponBase::setWakeUpState(const ActorLinkConstDataAccess& accessor) {
    if (auto* weapon = sead::DynamicCast<WeaponBase>(accessor.getActor()))
        weapon->setWakeUpState();
}

void WeaponBase::onHolderDeleteRequested(const ActorLinkConstDataAccess& accessor,
                                         BaseProc* holder) {
    if (auto* weapon = sead::DynamicCast<WeaponBase>(accessor.getActor()))
        weapon->onHolderDeleteRequested(holder);
}

}  // namespace ksys::act
