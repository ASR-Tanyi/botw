#include "Game/Actor/Behavior/behaviorAnimalAttack.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSensorUserTag.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::behavior {

static void setAttackParams(ksys::act::Actor* actor, s32 impact) {
    auto* sensor = uking::act::getActorAttackSensor(actor);
    const s32& power = actor->getParam()->getRes().mGParamList->getAttack()->mPower.ref();
    sensor->setAttackParams(0x2000, impact, power, 0, 0.0, 0, 1, -1, false, 1, -1);
}

AnimalAttack::AnimalAttack(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

AnimalAttack::~AnimalAttack() = default;

bool AnimalAttack::init_(sead::Heap* heap) {
    return true;
}

void AnimalAttack::enter() {
    auto* actor = mActor;
    mIsAttacking = false;
    uking::act::addAtkBodyToWorldByName(actor, mAtkRigidName_s, &actor->getMtx());

    if (auto* physics = mActor->getPhysics()) {
        auto* bodies = physics->findRigidBodySet(uking::act::getStr_Body());
        if (bodies && bodies->getRigidBodies().size() > 0)
            mBody = bodies->getRigidBody(0);
    }

    if (*mIsUseASEventAtCollision_s) {
        uking::act::setAtkBodyNoHitByName(actor, mAtkRigidName_s, nullptr);
        return;
    }

    if (mBody)
        mBody->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
    setAttackParams(actor, 2);
}

void AnimalAttack::calc() {
    if (*mIsUseASEventAtCollision_s)
        updateAttackBodyByASEvent();
}

void AnimalAttack::updateAttackBodyByASEvent() {
    auto* actor = mActor;
    auto* as_list = actor->getASList();
    if (!as_list)
        return;

    ksys::as::ASEventInfo info;
    if (!mIsAttacking &&
        as_list->checkEventOnAnySlot(3, &info, &ksys::as::ASPlayer::checkHoldEvent, true)) {
        s32 impact = 2;
        if (info.value == "Middle")
            impact = 1;
        else if (info.value == "Huge")
            impact = 4;

        if (mBody)
            mBody->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
        setAttackParams(actor, impact);
        uking::act::addAtkBodyToWorldByName(actor, mAtkRigidName_s, &actor->getMtx());
        uking::act::enableAtkSensorBodyByName(actor, mAtkRigidName_s, nullptr);
        mIsAttacking = true;
    } else if (mIsAttacking &&
               !as_list->checkEventOnAnySlot(3, &info, &ksys::as::ASPlayer::checkHoldEvent, true)) {
        if (mBody)
            mBody->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
        uking::act::setAtkBodyNoHitByName(actor, mAtkRigidName_s, nullptr);
        mIsAttacking = false;
    }
}

void AnimalAttack::leave() {
    if (mBody)
        mBody->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
    uking::act::removeAtkBodyFromWorldByName(mActor, mAtkRigidName_s);
}

void AnimalAttack::loadParams() {
    getStaticParam(&mIsUseASEventAtCollision_s, "IsUseASEventAtCollision");
    getStaticParam(&mAtkRigidName_s, "AtkRigidName");
}

}  // namespace uking::behavior
