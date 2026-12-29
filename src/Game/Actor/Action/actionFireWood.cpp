#include "Game/Actor/Action/actionFireWood.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Event/evtEventUtil.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

FireWood::FireWood(const InitArg& arg) : FireBurnBase(arg) {}

FireWood::~FireWood() = default;

bool FireWood::init_(sead::Heap* heap) {
    return FireBurnBase::init_(heap);
}

void FireWood::enter_(ksys::act::ai::InlineParamPack* params) {
    FireBurnBase::enter_(params);
    mIsDemoCalled = false;
    if (auto* damage_mgr = mActor->getDamageMgr())
        damage_mgr->mField_34 = false;

    auto* actor = mActor;
    auto* main_body = actor->getMainBody();
    auto* barrier = actor->findPhysicsBody(ksys::act::getStr_Body().cstr(), "Barrier");

    auto* physics = mActor->getPhysics();
    auto* handler = ksys::phys::System::instance()->getStaticSystemGroupHandler(
        ksys::phys::ContactLayerType::Entity, ksys::phys::StaticGroupHandlerType::_1);
    if (physics)
        physics->setGroupHandler(handler);

    if (main_body && actor->getMapObject())
        main_body->changeMotionType(ksys::phys::MotionType::Fixed);

    if (barrier) {
        barrier->setContactAll();
        barrier->disableContactLayer(ksys::phys::ContactLayer::EntitySmallObject);
    }
}

void FireWood::leave_() {
    FireBurnBase::leave_();
}

void FireWood::loadParams_() {
    FireBurnBase::loadParams_();
    mActor->getRootAi()->getAITreeVariable2(&mIsDrop_a, "IsDrop");
}

void FireWood::calc_() {
    FireBurnBase::calc_();

    if (!mIsDemoCalled)
        return;
    auto* mgr = ksys::evt::Manager::instance();
    if (!mgr || mgr->getActiveContext() || mgr->getFlags1d2f4().isOn(0x100))
        return;
    mIsDemoCalled = false;
    if (auto* damage_mgr = mActor->getDamageMgr())
        damage_mgr->mField_34 = false;
}

void FireWood::setBurning(bool burning) {
    mIsBurning = burning;
    if (burning) {
        ksys::act::enableAttClient(mActor, "KillTime");
        mActor->emitBasicSigOn();
        if (*mIsDrop_a) {
            auto* body = mActor->findPhysicsBody(ksys::act::getStr_Body().cstr(), "Cutting");
            if (body)
                body->addToWorld();
        }
    } else {
        ksys::act::disableAttClient(mActor, "KillTime");
        mActor->emitBasicSigOff();
        if (*mIsDrop_a) {
            auto* body = mActor->findPhysicsBody(ksys::act::getStr_Body().cstr(), "Cutting");
            if (body)
                body->removeFromWorld();
        }
    }
}

bool FireWood::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(ksys::act::AttActionCode::KillTime) && mIsBurning &&
        canTriggerDemo()) {
        if (!event::callDemo007_1(mActor))
            return false;
        mIsDemoCalled = true;
        if (auto* damage_mgr = mActor->getDamageMgr())
            damage_mgr->mField_34 = true;
        return true;
    }
    return FireBurnBase::handleMessage_(message);
}

bool FireWood::canTriggerDemo() {
    if (mActor->isDeletedOrDeleting())
        return false;

    auto* param = mActor->getParam();
    if (!param)
        return true;
    auto* damage_param = param->getRes().mDamageParam;
    if (!damage_param || !damage_param->mBreakable.ref())
        return true;

    const s32* life = mActor->getLife();
    if (life && *life < 1)
        return false;

    auto* damage_mgr = sead::DynamicCast<act::DamageMgr>(mActor->getDamageMgr());
    if (damage_mgr && (damage_mgr->checkFlag216(2) || s32(damage_mgr->getDamage()) > 0))
        return false;
    return true;
}

}  // namespace uking::action
