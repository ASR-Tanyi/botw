#include "Game/Actor/AI/aiStalPartRoot.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

StalPartRoot::StalPartRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

StalPartRoot::~StalPartRoot() = default;

bool StalPartRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void StalPartRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        mPrevE90 = enemy->getE90();
        if (auto* enemy2 = sead::DynamicCast<act::Enemy>(mActor))
            enemy2->setE90(3);
        act::addTgtRigidBodiesToWorld(enemy);
        act::restoreTgtBodyContactLayer(enemy);
        act::setActorStasisFlags10And4(enemy);
    }

    if (*mInvincibleTime_s > 0) {
        mInvincibleTimer.reset(*mInvincibleTime_s);
        setInvincible(true);
    }
    mFlags.set(Flag::Changeable);
    changeChild("通常");
}

void StalPartRoot::setInvincible(bool invincible) {
    if (mIsInvincible == invincible)
        return;

    auto* actor = mActor;
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    auto* body = actor->getMainBody();
    if (enemy) {
        auto* damage_status = enemy->getElementState();
        if (invincible) {
            addDamageCallback(enemy, 4, &mAttackCallback);
            addDamageCallback(enemy, 5, &mImpulseCallback);
            act::markChemicalForRemoval(enemy->getChemicalStuff());
            if (body) {
                body->enableContactLayer(ksys::phys::ContactLayer::EntityNPC);
                body->enableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
            }
            if (damage_status)
                damage_status->setInvincible(true);
        } else {
            removeDamageCallback(enemy, &mAttackCallback);
            removeDamageCallback(enemy, &mImpulseCallback);
            if (auto* chemical = enemy->getChemicalStuff()) {
                act::addChemicalToWorld(chemical);
                chemical->sub_7100D8EEE0();
            }
            if (body) {
                body->disableContactLayer(ksys::phys::ContactLayer::EntityNPC);
                body->disableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
            }
            if (damage_status) {
                damage_status->setInvincible(false);
                for (s32 i = 0; i < 12; ++i)
                    damage_status->endStatus(i);
            }
            mInvincibleTimer.reset(-1);
        }
    }
    mIsInvincible = invincible;
}

void StalPartRoot::calc_() {
    if (!(*mInvincibleTime_s > 0) || mInvincibleTimer.hasEnded())
        return;

    auto* chemical = mActor->getChemicalStuff();
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        if (auto* damage_status = enemy->getElementState()) {
            for (s32 i = 0; i < 12; ++i)
                damage_status->endStatus(i);
        }
    }
    if (chemical)
        chemical->sub_7100D8EEE0();

    mInvincibleTimer.update();
    if (mInvincibleTimer.hasEnded()) {
        setInvincible(false);
        return;
    }
    if (chemical && chemical->isFlag2Set())
        act::markChemicalForRemoval(chemical);
}

void StalPartRoot::leave_() {
    auto* actor = mActor;
    if (auto* enemy = sead::DynamicCast<act::Enemy>(actor))
        enemy->setE90(3);
    ksys::act::disableAllAttClients(actor);
    setInvincible(false);
    actor->resetConnectedCalcParent(false);
    resetCarriedStateMaybe(actor);
}

void StalPartRoot::loadParams_() {
    getStaticParam(&mInvincibleTime_s, "InvincibleTime");
}

bool StalPartRoot::handleMessage_(const ksys::Message* message) {
    if (message->getType() == ksys::MessageType(0x3000003))
        setInvincible(false);
    return false;
}

}  // namespace uking::ai
