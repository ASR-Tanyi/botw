#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace ksys::act {

namespace {
BaseProcLink sDummyBaseProcLink;
}  // namespace

BaseProcLink& getDummyBaseProcLink() {
    return sDummyBaseProcLink;
}

Actor::Actor(const CreateArg& arg) : BaseProc(arg) {
    mJobHandlers[BaseProcMgr::getConstant0()] = &mJob0;
    mJobHandlers[BaseProcMgr::getConstant1()] = &mJob1;
    mJobHandlers[BaseProcMgr::getConstant2()] = &mJob2;
    mJobHandlers[BaseProcMgr::getConstant4()] = &mJob4;

    mUnk1.actor = this;
    mUnk1._4 = 0;
}

Actor::~Actor() {
    // FIXME
}

void Actor::clearFlag(Actor::ActorFlag flag) {
    mActorFlags.resetBit(flag);
}

bool Actor::checkFlag(Actor::ActorFlag flag) const {
    return mActorFlags.isOnBit(flag);
}

void Actor::setFlag(Actor::ActorFlag flag) {
    setFlag(flag, true);
}

void Actor::setFlag(Actor::ActorFlag flag, bool on) {
    mActorFlags.changeBit(flag, on);
}

const sead::SafeString& Actor::getProfile() const {
    return mActorParam->getProfile();
}

const char* Actor::getUniqueName() const {
    const char* unique_name = nullptr;

    if (mMapObjIter.tryGetParamStringByKey(&unique_name, "UniqueName"))
        return unique_name;

    if (mUniqueName && mUniqueName->unique_name)
        unique_name = mUniqueName->unique_name->cstr();

    return unique_name;
}

void Actor::handleAck(const MessageAck& ack) {
    if (m80())
        return;

    if (mRootAi)
        mRootAi->handleAck(ack);
}

int Actor::handleMessage(const Message& message) {
    const auto result = doHandleMessage_(message);
    switch (result) {
    default:
        return 0;
    case HandleMessageResult::_1:
        return 1;
    case HandleMessageResult::_2:
        m107();
        return 1;
    }
}

phys::CharacterController* Actor::getCharacterController() {
    if (!mPhysics)
        return nullptr;
    return mPhysics->getCharacterController();
}

f32 Actor::getMass() {
    if (auto* controller = getCharacterController()) {
        if (auto* body = controller->getRigidBody())
            return body->getMass();
    }
    if (auto* body = getMainBody())
        return body->getMass();
    return 0.0f;
}

void Actor::setBodyVelocityMaybe(const sead::Vector3f& vel, const sead::Vector3f& ang_vel) {
    if (auto* body = getMainBody()) {
        body->setLinearVelocity(vel);
        body->setAngularVelocity(ang_vel);
    }
    if (auto* controller = getCharacterController()) {
        controller->sub_7100F5F6FC(vel);
        controller->sub_7100F5FB24(ang_vel);
    }
}

const phys::RigidBody* Actor::findPhysicsBody(const char* group_name,
                                              const char* body_name) const {
    const phys::InstanceSet* physics = mPhysics;
    if (!physics)
        return nullptr;
    const phys::RigidBodySet* group = physics->findRigidBodySet(group_name);
    if (!group)
        return nullptr;
    return group->findBodyByHavokName(body_name);
}

phys::RigidBodySet* Actor::getRigidBody(const char* name) const {
    const phys::InstanceSet* physics = mPhysics;
    if (!physics)
        return nullptr;
    return physics->findRigidBodySet(name);
}

bool Actor::checkSignal(map::MapLinkDefType type) const {
    if (!mMapObject)
        return false;
    auto* links = mMapObject->getLinkData();
    return links && links->mLinksToSelf.checkLink(type, false);
}

bool Actor::hasForbidAttentionLink() const {
    if (!mMapObject)
        return false;
    auto* links = mMapObject->getLinkData();
    if (!links)
        return false;
    if (!links->mLinksToSelf.findLinkWithType(map::MapLinkDefType::ForbidAttention))
        return false;
    return mUniqueName && mUniqueName->change_attention_type.isEmpty();
}

map::ObjectLink* Actor::findPlacementLinkWithType(map::MapLinkDefType type) const {
    if (!mMapObject)
        return nullptr;
    auto* links = mMapObject->getLinkData();
    if (!links)
        return nullptr;
    return links->mLinksToSelf.findLinkWithType(type);
}

bool Actor::checkLinkSignal(map::MapLinkDefType type) const {
    if (!mMapObject)
        return false;
    auto* links = mMapObject->getLinkData();
    return links && links->mLinksOther.checkLink(type, true);
}

void Actor::setStasisFlag(StasisFlag flags) {
    if (mStasisFlags.isOn(flags))
        return;
    mStasisFlags.set(flags);
    mActorFlags2.set(ActorFlag2::_400000);
}

void Actor::resetStasisFlag(StasisFlag flags) {
    if (!mStasisFlags.isOn(flags))
        return;
    mStasisFlags.reset(flags);
    mActorFlags2.set(ActorFlag2::_400000);
}

void Actor::setWarpEffectValueMaybe(f32 value) {
    if (_4f4 != value) {
        _4f4 = value;
        if (mModel)
            gfx::UkingModelRenderOptionsMgr::instance()->setProcDiscard(mModel, value);
    }
}

void Actor::setModelOpacity(f32 opacity) {
    if (_4f0 == opacity)
        return;
    _4f0 = opacity;
    _68e = true;
}

void Actor::applyModelOpacity() {
    if (!_68e)
        return;

    const f32 opacity = m139();
    if (mModel) {
        const bool x = mStartModelOpacity < 1.0f && !mActorFlags.isOnBit(ActorFlag(33));
        gfx::UkingModelRenderOptionsMgr::instance()->setOpacity(mModel, opacity, x);
    }
    m61(opacity);
    _68e = false;
}

}  // namespace ksys::act
