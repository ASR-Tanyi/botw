#include "Game/Actor/actDynamicActor.h"
#include <gsys/gsysModel.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Damage/actDamageMgr.h"
#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/actActorAtk.h"
#include "Game/Actor/actActorContactCollector.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDropData.h"
#include "Game/Actor/actMagneComponent.h"
#include "Game/Actor/actRagdollHelper.h"
#include "Game/Actor/actSensorUtil.h"
#include "Game/Actor/actSpeedTerrorEmitter.h"
#include "Game/gamePauseCtrl.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Map/mapDebug.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyShown.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkInfoData.h"

namespace uking::act {

ksys::act::BaseProc* DynamicActor::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) DynamicActor(arg);
}

DynamicActor::DynamicActor(const CreateArg& arg) : Actor(arg) {
    _1c0 = 3;
}

DynamicActor::~DynamicActor() = default;

AttackImpulseParams::AttackImpulseParams(const sead::Vector3f& impulse_, const sead::Vector3f& pos_,
                                         void* a3, bool a4, bool a5)
    : impulse(impulse_), pos(pos_), _18(a3), _20(a4), _21(a5) {}

void DynamicActor::applyImpulse(const sead::Vector3f& impulse, const sead::Vector3f& pos, bool a3,
                                bool a4, bool a5) {
    if (mImpulseModifier) {
        AttackImpulseParams params(impulse, pos, nullptr, false, false);
        mImpulseModifier->invoke(&params);
        sub_71011D8718(params.impulse, params.pos, params._20, params._21, a4, -1, a3, a5);
    } else {
        sub_71011D8718(impulse, pos, false, false, a4, -1, a3, a5);
    }
}

bool DynamicActor::prepareInit_(sead::Heap* heap, PrepareArg& arg) {
    if (!constructActorAtk(heap))
        return false;

    if (!initRagdollHelper(heap))
        return false;

    if (!initContactCollector(heap))
        return false;

    if (getContactCollector() && mContactCollector && !mContactCollector->init(heap, nullptr))
        return false;

    mMagneComponent = new (heap) MagneComponent;
    if (!mMagneComponent)
        return false;
    mMagneComponent->init(this);

    if (!createDamageMgr(heap))
        return false;

    if (getProfile() == "MapDynamicActive" || getProfile() == "MapDynamicPassive") {
        if (!ksys::act::isTreeOrScaffoldOrSignboard(this) &&
            !ksys::act::hasTag(this, ksys::act::tags::NotGenerateSpeedTerror) &&
            !ksys::act::hasTag(this, ksys::act::tags::IsRaft)) {
            auto* body = getMainBody();
            if ((body && body->getMotionType() == ksys::phys::MotionType::Dynamic) ||
                ksys::act::hasTag(this, ksys::act::tags::CanLift) ||
                ksys::act::hasTag(this, ksys::act::tags::IsDomino)) {
                mSpeedTerrorEmitter = new (heap) SpeedTerrorEmitter;
                if (!mSpeedTerrorEmitter)
                    return false;
                mSpeedTerrorEmitter->init(heap, this);
            }
        }
    }

    return initDropData(heap);
}

bool DynamicActor::constructActorAtk(sead::Heap* heap) {
    if (!actorHasTgtBody(this))
        return true;
    mAtk = ActorAtk::makeForActor(this, heap);
    return mAtk != nullptr;
}

bool DynamicActor::initRagdollHelper(sead::Heap* heap) {
    if (!getRagdollInstance())
        return true;
    mRagdollHelper = new (heap) RagdollHelper(this);
    return mRagdollHelper && mRagdollHelper->init(heap);
}

bool DynamicActor::initContactCollector(sead::Heap* heap) {
    if (!getCharacterController()) {
        auto* body = getMainBody();
        if (!body || !body->getContactPointInfo())
            return true;
    }

    mContactCollector = new (heap) ActorContactCollector(this);
    return mContactCollector != nullptr;
}

bool DynamicActor::initDropData(sead::Heap* heap) {
    mDropData = makeDropData(this, heap);
    return true;
}

void DynamicActor::onPreDeleteStart_(PrepareArg& arg) {}

void DynamicActor::preDelete2_(const PreDeleteArg& arg) {
    if (mContactCollector) {
        mContactCollector->free();
        delete mContactCollector;
        mContactCollector = nullptr;
    }

    destroyActorAtk();
    deleteRagdollHelper();

    delete mMagneComponent;
    mMagneComponent = nullptr;

    destroyDamageMgr();

    if (mSpeedTerrorEmitter) {
        mSpeedTerrorEmitter->finalize();
        delete mSpeedTerrorEmitter;
        mSpeedTerrorEmitter = nullptr;
    }

    deleteDropData();
}

void DynamicActor::destroyActorAtk() {
    if (mAtk) {
        mAtk->free();
        delete mAtk;
        mAtk = nullptr;
    }
}

void DynamicActor::deleteRagdollHelper() {
    if (mRagdollHelper) {
        mRagdollHelper->finalize();
        delete mRagdollHelper;
        mRagdollHelper = nullptr;
    }
}

void DynamicActor::deleteDropData() {
    if (mDropData) {
        DropData::destroy(mDropData);
        mDropData = nullptr;
    }
}

s32 DynamicActor::getExtraHeapSize() {
    return ksys::act::hasTag(this, ksys::act::tags::TreasureBox) ? 0xa90 : 0;
}

bool DynamicActor::createDamageMgr(sead::Heap* heap) {
    if (!hasAtkOrDamageParamMaybe(this))
        return true;
    mDamageMgr = makeDamageMgr(this, heap);
    return mDamageMgr != nullptr;
}

void DynamicActor::destroyDamageMgr() {
    if (auto* damage_mgr = mDamageMgr) {
        damage_mgr->freeCallbacks();
        damage_mgr->preDelete1();
        damage_mgr->preDelete2();
        delete mDamageMgr;
        mDamageMgr = nullptr;
    }
}

// NON_MATCHING: the message about the constraint link is placed before the code that uses the link
void DynamicActor::enterCalcSetup() {
    mDynamicActorFlags.makeAllZero();
    if (auto* status = getElementState())
        status->reset();

    if (auto* info = ksys::act::InfoData::instance()) {
        const char* user = info->getXLinkUser(getName().cstr());
        if (auto* xlink_info = ksys::xlink::InfoData::instance())
            setFlag8(xlink_info->getXLinkSettingIsIgnoreDamageToObject(user));
    }

    _a69 = 0;
    initLife();

    if (auto* body = getMainBody()) {
        bool has_constraint_link = false;
        if (mConstraints.size() != 0) {
            const auto link_constraints = [this] {
                bool linked = false;
                for (s32 i = 0, num = mConstraints.size(); i < num; ++i) {
                    auto* constraint = mConstraints.get(i);
                    if (!constraint || constraint->getTypeMaybe() != 0)
                        continue;
                    auto* other_body = constraint->getBody(1);
                    if (!other_body)
                        continue;
                    auto* tag =
                        sead::DynamicCast<ksys::act::PhysicsUserTag>(other_body->getUserTag());
                    if (!tag)
                        continue;
                    auto* actor = tag->getActor(nullptr, nullptr);
                    if (!actor)
                        continue;
                    if (auto* physics = actor->getPhysics()) {
                        linkGroupHandlers(physics);
                        linked = true;
                    }
                }

                return linked;
            };
            has_constraint_link = link_constraints();
            if (body->getMotionType() == ksys::phys::MotionType::Keyframed) {
                body->changeMotionType(ksys::phys::MotionType::Dynamic);
                body->updateCollidableQualityType(true);
            }
        }

        if (auto* object = mMapObject) {
            auto* link_data = object->getLinkData();
            auto* link =
                link_data ?
                    link_data->findLinkWithType(ksys::map::MapLinkDefType::PhysSystemGroup) :
                    nullptr;
            if (link) {
                if (!has_constraint_link) {
                    if (auto* actor = link->getObjectActor()) {
                        if (auto* physics = actor->getPhysics())
                            linkGroupHandlers(physics);
                    }
                } else {
                    ksys::map::printDebugMsg(object,
                                             sead::FormatFixedSafeString<128>(
                                                 "はシステムグループリンクが設定されていますが「コ"
                                                 "ンストレイントリンク」があるので無効です"),
                                             nullptr);
                }
            }
        }
    }

    addBodyAndCharacterControllerToWorld(this);
    addTgtAndChemicalBodiesToWorld(this);
    if (mRagdollHelper)
        mRagdollHelper->setupBodies();

    if (auto* character = getNavMeshCharacter()) {
        ksys::phys::HavokAI::instance()->addCharacter(character);
        character->setPosition(mMtx.getTranslation());
        character->setFrontDir(mMtx.getBase(2));
    }

    mFallHighestPosY = mMtx(1, 3);
    if (auto* damage_mgr = getDamageMgr())
        damage_mgr->clearCallbacks();

    if (ksys::act::isPlayerProfile(this)) {
        setAttackSensorTargetMaskFFFD(getActorAttackSensor(this));
        setAttackSensorGroup1(getActorTgtSensor(this));
    } else if (ksys::act::isNPCProfile(this)) {
        setAttackSensorTargetMask8(getActorAttackSensor(this));
        setAttackSensorGroup2(getActorTgtSensor(this));
    } else if (ksys::act::isEnemyProfile(this)) {
        setAttackSensorTargetMask15(getActorAttackSensor(this));
        setAttackSensorGroup8(getActorTgtSensor(this));
    } else if (getProfile() == "Prey") {
        setAttackSensorTargetMask5(getActorAttackSensor(this));
        setTgtSensorGroup16(getActorTgtSensor(this));
    } else if (getProfile() == "CapturedActor") {
        setAttackSensorTargetMask1(getActorAttackSensor(this));
        setTgtSensorGroup16_0(getActorTgtSensor(this));
    } else {
        setAttackSensorTargetMaskFFFF(getActorAttackSensor(this));
        setAttackSensorGroup4(getActorTgtSensor(this));
    }

    mDynamicActorFlags.set(1);
    if (mPhysics) {
        if (auto* bodies = mPhysics->findRigidBodySet("NavMeshCut"))
            bodies->addToWorld();
        mPhysics->addNavMeshCutsMaybe(nullptr);
    }
}

void DynamicActor::onEnterCalcInit() {
    if (mMagneComponent)
        mMagneComponent->init(this);

    if (sub_7100EE1D18()) {
        mJobHandlers[int(ksys::act::JobType::Calc2)] = nullptr;
        mJob1.setDelegate(this, &DynamicActor::job1_2);
    }

    if (auto* status = getElementState())
        status->setInvincible(checkFlag(ActorFlag::_25));
}

void DynamicActor::preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) {
    if (mActorFlags2.isOn(ActorFlag2::_200))
        sub_7100EE9B68(setter);

    if (auto* status = getElementState()) {
        status->setFlag2(mActorFlags2.isOn(ActorFlag2::_40));
        status->update();
    }

    if (auto* chemical = getChemicalStuff())
        chemical->setFlag800000(mDynamicActorFlags.isOn(2));
    mDynamicActorFlags.reset(2);

    if (mMagneComponent)
        mMagneComponent->updateMagneGrabState();

    if (auto* damage_mgr = sead::DynamicCast<DamageManagerBase>(mDamageMgr))
        damage_mgr->applyAttackInfoStateChangeDamage();
    calcDamage();

    if (mChemical && mChemical->isBurntOutMaybe() && mDropData)
        mDropData->setFlag4();

    if (ksys::act::hasTag(this, ksys::act::tags::RotMoveFollowPreCalc) && mModel) {
        sead::Matrix34f mtx;
        getHomeMtx(&mtx);
        mModel->setMatrix(mtx);
    }
}

void DynamicActor::preCalc() {
    if (auto* status = getElementState())
        status->setInvincible(checkFlag(ActorFlag::_25));

    calcRagdoll();

    if (mSpeedTerrorEmitter)
        mSpeedTerrorEmitter->updateRegistration(false);

    if (!mFieldBodyGroup)
        return;

    auto* body = getMainBody();
    if (!body || body->getMotionType() != ksys::phys::MotionType::Keyframed ||
        ksys::act::hasTag(this, ksys::act::tags::DisableDgnRotMoveFollow)) {
        return;
    }

    sead::Matrix34f mtx;
    getHomeMtx(&mtx);
    if (mPhysics && !mPhysics->sub_7100FBDF08(body))
        body->changePositionAndRotation(mtx, sead::Mathf::epsilon());
}

// NON_MATCHING: scheduling differences in the inlined startPartialRagdoll
void DynamicActor::calcRagdoll() {
    if (!mRagdollHelper || hasElementState(3) || mActorFlags2.isOn(ActorFlag2::_40))
        return;

    if (!mDynamicActorFlags.isOn(1)) {
        mRagdollHelper->calcBlend();
        return;
    }

    auto* damage_mgr = getDamageManager(this);
    if (!damage_mgr)
        return;

    if (mRagdollHelper->hasImpulseHelper()) {
        switch (damage_mgr->getField54()) {
        case 2:
        case 5:
        case 15:
        case 17:
        case 21:
            startPartialRagdoll(damage_mgr);
            break;
        case 22:
        case 27:
        case 30:
            if (isForceSmallRagdoll())
                startPartialRagdoll(damage_mgr);
            break;
        }
    }

    mRagdollHelper->calcBlend();
}

inline void DynamicActor::linkGroupHandlers(ksys::phys::InstanceSet* physics) {
    mPhysics->linkGroupHandlerMaybe(physics->getGroupHandler(ksys::phys::ContactLayerType::Entity),
                                    ksys::phys::ContactLayerType::Entity);
    mPhysics->linkGroupHandlerMaybe(physics->getGroupHandler(ksys::phys::ContactLayerType::Sensor),
                                    ksys::phys::ContactLayerType::Sensor);
}

KSYS_ALWAYS_INLINE inline void DynamicActor::startPartialRagdoll(DamageManagerBase* damage_mgr) {
    sead::Vector3f impulse;
    damage_mgr->getDamageImpulse(&impulse);

    RagdollDamageInfo info(true);
    info.is_in_air = !act::isBgGroundHit(this, false);
    damage_mgr->getAttackSourceMtx(&info.source_mtx);
    info.impulse = impulse;
    info._5f = damage_mgr->getAttackInfoFlagFC();
    info.attack_type = damage_mgr->getField50();
    info.damage_type = damage_mgr->getField54();
    info.power = damage_mgr->getField40();
    info.is_head_shot = damage_mgr->checkDamageFlags(0);
    damage_mgr->getAttackDirType(&info.dir_type);
    damage_mgr->getPosition(&info.pos);
    info._5c = static_cast<DamageMgr*>(damage_mgr)->sub_71006EE2B0();
    info.is_attacker_source = *damage_mgr->getAttacker() == *damage_mgr->getDamageSourceProcLink();
    mRagdollHelper->startPartialFromDamage(&info);
}

// NON_MATCHING: the state and the gravity share a stack slot in the original
void DynamicActor::postCalc() {
    const auto should_reset_highest_pos = [this] {
        if (mRagdollHelper && mRagdollHelper->isFullyActiveWithImpulseHelper())
            return mPhysics && mPhysics->hasRagdollContactPointInfo();

        if (auto* controller = getCharacterController()) {
            const auto state = controller->getState();
            if (u32(state) > 1)
                return true;
            return act::isBgGroundHit(this, false);
        }

        if (!getMainBody())
            return true;

        const sead::Vector3f gravity = act::getActorGravity(this) * (1.0f / (30.0f * 30.0f));
        if (sead::Mathf::equalsEpsilon(gravity.length(), 0.0f))
            return true;

        return sead::DynamicCast<ActorContactCollector>(getContactCollector()) &&
               act::isBgGroundHit(this, false);
    };

    if (should_reset_highest_pos()) {
        sead::Vector3f pos;
        mMtx.getTranslation(pos);
        mFallHighestPosY = pos.y;
    } else {
        mFallHighestPosY = sead::Mathf::max(mFallHighestPosY, mMtx(1, 3));
    }

    if (!mModelBindInfo)
        updateMtxFromControllerMaybe();

    if (mFieldBodyGroup) {
        auto* body = getMainBody();
        if (body && body->getMotionType() == ksys::phys::MotionType::Keyframed &&
            !ksys::act::hasTag(this, ksys::act::tags::DisableDgnRotMoveFollow)) {
            getHomeMtx(&mMtx);
            nullsub_4648();
        }
    }

    if (mMagneComponent)
        mMagneComponent->calcMagneGrab();
}

void DynamicActor::postSensorCalc() {
    if (auto* status = getElementState())
        status->updateFromActor();

    if (mMagneComponent)
        mMagneComponent->updateMagneConnectEffectMtx();

    auto* damage_mgr = getDamageMgr();
    if (damage_mgr && damage_mgr->getField54() == 34)
        sendMessage(*mMsgTransceiver.getId(), ksys::MessageType(0x3000004), nullptr, true);
}

DynamicActor::IsSpecialJobTypeResult DynamicActor::isSpecialJobType_(ksys::act::JobType type) {
    if (mActorFlags2.isOn(ActorFlag2::_200) && PauseCtrl::instance()->testFlag(2))
        return IsSpecialJobTypeResult::Yes;
    return Actor::isSpecialJobType_(type);
}

void DynamicActor::onDeleteRequested_(DeleteReason reason) {
    Actor::onDeleteRequested_(reason);
    if (mMagneComponent)
        mMagneComponent->cancelMagneGrabIfTarget();
}

void DynamicActor::onSleepRequested_(SleepWakeReason reason) {
    Actor::onSleepRequested_(reason);
    if (mMagneComponent)
        mMagneComponent->cancelMagneGrabIfTarget();
}

bool DynamicActor::startPreparingForPreDelete_() {
    if (!Actor::startPreparingForPreDelete_())
        return false;
    if (mRagdollHelper && !mRagdollHelper->removeFromWorldAndResetLinks())
        return false;
    if (mSpeedTerrorEmitter)
        return mSpeedTerrorEmitter->removeSensorBody();
    return true;
}

void DynamicActor::calcDamage() {
    act::calcDamage(this);
}

void DynamicActor::onEnterDelete_() {
    Actor::onEnterDelete_();
}

void DynamicActor::startRagdollBlowFromDamage(const RagdollDamageInfo& info) {
    if (mRagdollHelper)
        mRagdollHelper->startBlowFromDamage(&info);
}

void DynamicActor::getRagdollImpulseValuesMaybe(sead::Vector3f* values) {
    if (mRagdollHelper)
        mRagdollHelper->getImpulseValuesMaybe(values);
}

f32 DynamicActor::getRagdollImpulseTimeSecMaybe() {
    return mRagdollHelper ? mRagdollHelper->getImpulseTimeSecMaybe() : 0.0f;
}

void DynamicActor::setRagdollMode(bool on) {
    if (!mRagdollHelper)
        return;
    if (on)
        mRagdollHelper->start();
    else
        mRagdollHelper->end();
}

ksys::act::Actor* DynamicActor::m31() {
    if (mActorFlags2.isOn(ActorFlag2::_40000000))
        return sead::DynamicCast<ksys::act::Actor>(getConnectedCalcParent());
    if (mParentActorLink.hasProc())
        return sead::DynamicCast<ksys::act::Actor>(mParentActorLink.getProc(nullptr, nullptr));
    return Actor::m31();
}

ksys::act::Actor* DynamicActor::m48() {
    return nullptr;
}

ksys::act::ActorAtkBase* DynamicActor::getAtk() {
    return mAtk;
}

ksys::act::ActorContactCollectorBase* DynamicActor::getContactCollector() {
    return mContactCollector;
}

ksys::act::IDamageManager* DynamicActor::getDamageMgr() {
    return mDamageMgr;
}

ksys::act::IDropData* DynamicActor::getDropData() {
    return mDropData;
}

// NON_MATCHING: the address of the link is recomputed
bool DynamicActor::handleActorMessage(const ksys::Message& message) {
    if (message.getType() == ksys::MessageType(0x800000b)) {
        mDynamicActorFlags.set(2);
        return true;
    }
    if (message.getType() == ksys::MessageType(0x80000ad)) {
        mDynamicActorFlags.set(4);
        return true;
    }
    if (message.getType() == ksys::MessageType(0x80000ae)) {
        mDynamicActorFlags.reset(4);
        return true;
    }
    if (message.getType() == ksys::MessageType(0x80000bc)) {
        ++_a69;
        return true;
    }
    if (message.getType() == ksys::MessageType(0x80000bd)) {
        if (_a69 > 0)
            --_a69;
        return true;
    }
    if (message.getType() == ksys::MessageType(0x80000c2)) {
        if (auto* physics = mPhysics) {
            for (s32 i = 0, num = physics->getNum100(); i < num; ++i) {
                if (auto* x = physics->sub_7100FC00EC(i))
                    x->sub_7100F7FAC8(true);
            }
        }
    }
    if (message.getType() == ksys::MessageType(0x80000c3)) {
        if (auto* physics = mPhysics) {
            for (s32 i = 0, num = physics->getNum100(); i < num; ++i) {
                if (auto* x = physics->sub_7100FC00EC(i))
                    x->sub_7100F7FAC8(false);
            }
        }
    }

    if (mDamageMgr && mDamageMgr->handleMessage(message))
        return true;
    if (mMagneComponent && mMagneComponent->handleActorMessage(message))
        return true;

    if (mSetParentActorReceiver.receive(message)) {
        mParentActorLink = mSetParentActorReceiver.mPayload.getData();
    } else if (mUnsetParentActorReceiver.receive(message)) {
        mParentActorLink.reset();
    } else if (mSetActorFlag13Receiver.receive(message)) {
        setFlag(ActorFlag::_13, true);
    } else if (mOnBoardReceiver.receive(message)) {
        if (_598) {
            auto& flags = _598->_26;
            flags = mOnBoardReceiver.mPayload.getData().is_on_board ? flags.getDirect() | 8 :
                                                                      flags.getDirect() & ~8;
        }
    }
    return false;
}

// NON_MATCHING: the address of the link is computed before the lock is taken
bool MessageReceiverSetParentActor::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x80000cc, &mPayload);
}

bool MessageReceiverUnsetParentActor::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x80000cd);
}

bool MessageReceiverSetActorFlag13Maybe::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x80000ce);
}

bool MessageReceiverOnBoardMaybe::receive(const ksys::Message& message) {
    return receiveImpl(message, 0x80000cf, &mPayload);
}

void DynamicActor::initLife() {
    const s32 max_life = getMaxLife();
    if (auto* life = getLife())
        *life = max_life;
}

void DynamicActor::m53() {
    if (auto* status = getElementState())
        status->isStatusUpdateSuspended();
}

void DynamicActor::setDamageFromNpcFlag(bool on) {
    if (mDropData)
        mDropData->setFlag1(on);
}

bool DynamicActor::actorAIGetBool(const ksys::act::ActorLinkConstDataAccess& accessor,
                                  const sead::SafeString& key) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    return actor->actorAIGetBool(key, false);
}

bool DynamicActor::getBoolParam(const ksys::act::ActorLinkConstDataAccess& accessor,
                                const sead::SafeString& key) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    return actor->getBoolParam(key, false);
}

bool DynamicActor::isEnemyShownHappy(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    const auto* param = actor->getParam()->getRes().mGParamList->getEnemyShown();
    if (param->mIsHappy.ref())
        return true;
    return param->mIsCasebyCase.ref() && actor->checkBasicSig();
}

bool DynamicActor::isEnemyShownSit(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    const auto* param = actor->getParam()->getRes().mGParamList->getEnemyShown();
    if (param->mIsSit.ref())
        return true;
    return param->mIsCasebyCase.ref() && !actor->checkBasicSig();
}

bool DynamicActor::isEnemyShownNoise(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    return actor->getParam()->getRes().mGParamList->getEnemyShown()->mIsNoise.ref();
}

bool DynamicActor::checkDamageFlag16AtLevel(const ksys::act::ActorLinkConstDataAccess& accessor,
                                            s32 level) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    auto* damage_mgr = sead::DynamicCast<DamageManagerBase>(actor->getDamageMgr());
    return damage_mgr ? damage_mgr->checkDamageFlag16AtLevel(level) : false;
}

bool DynamicActor::checkDamageFlag4AtLevel(const ksys::act::ActorLinkConstDataAccess& accessor,
                                           s32 level) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    auto* damage_mgr = sead::DynamicCast<DamageManagerBase>(actor->getDamageMgr());
    return damage_mgr ? damage_mgr->checkDamageFlag4AtLevel(level) : false;
}

bool DynamicActor::isBgGroundHit(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    accessor.debugLog(1, "isBgGroundHit");
    accessor.debugLog(2, "isBgGroundHit");
    return act::isBgGroundHit(actor, false);
}

bool DynamicActor::isAtIgnoreObstacle(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    auto* atk = sead::DynamicCast<ActorAtk>(actor->getAtk());
    return atk ? atk->isAtIgnoreObstacle() : false;
}

bool DynamicActor::isTgIgnoreObstacle(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    auto* atk = sead::DynamicCast<ActorAtk>(actor->getAtk());
    return atk ? atk->isTgIgnoreObstacle() : false;
}

bool DynamicActor::hasElementState(const ksys::act::ActorLinkConstDataAccess& accessor, s32 type) {
    auto* actor = accessor.getDerived<DynamicActor>();
    return actor ? actor->hasElementState(type) : false;
}

bool DynamicActor::hasAnyElementState(const ksys::act::ActorLinkConstDataAccess& accessor,
                                      u32 mask) {
    auto* actor = accessor.getDerived<DynamicActor>();
    return actor ? actor->hasAnyElementState(mask) : false;
}

void DynamicActor::attachGrabbedActor(const ksys::act::ActorLinkConstDataAccess& accessor,
                                      ksys::act::Actor* actor, s32 weapon_idx) {
    auto* base_actor = accessor.getActor();
    if (!base_actor)
        return;
    if (auto* grabbed_actor = sead::DynamicCast<DynamicActor>(base_actor))
        ai::attachGrabbedActor(actor, grabbed_actor, weapon_idx);
}

void DynamicActor::setCarriedLinkActorMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                                            ksys::act::Actor* carrier) {
    if (auto* actor = accessor.getActor())
        ai::setCarriedLinkActorMaybe(actor, carrier);
}

bool DynamicActor::checkDamageMgrFlag210(const ksys::act::ActorLinkConstDataAccess& accessor,
                                         s32 bit) {
    auto* actor = accessor.getActor();
    if (!actor)
        return false;
    auto* damage_mgr = actor->getDamageMgr();
    if (!sead::IsDerivedFrom<DamageMgr>(damage_mgr))
        return false;
    return bit != -1 && static_cast<DamageMgr*>(damage_mgr)->checkFlag210(bit);
}

s32 DynamicActor::getDefenceAddLevel(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getActor();
    if (!actor)
        return 0;
    auto* damage_mgr = sead::DynamicCast<DamageMgr>(actor->getDamageMgr());
    return damage_mgr ? damage_mgr->getDefenceAddLevel() : 0;
}

bool DynamicActor::isFlag4Set(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getDerived<DynamicActor>();
    return actor ? actor->mDynamicActorFlags.isOn(4) : false;
}

bool DynamicActor::isIgnoreDamageToObject(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = accessor.getDerived<DynamicActor>();
    return actor ? actor->mDynamicActorFlags.isOn(8) : false;
}

bool DynamicActor::isFlagA69Set(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = sead::DynamicCast<DynamicActor>(accessor.getActor());
    return actor && actor->_a69 != 0;
}

bool isInWaterIce(ksys::act::Actor* actor) {
    return actor->get68f() && int(actor->getWaterMaterialMaybe()) == ksys::phys::Material::Water &&
           ksys::phys::MaterialMask::getSubMaterialName(
               ksys::phys::Material::Water, actor->getWaterSubMaterialMaybe()) == "Water_Ice";
}

bool isInWaterHot(ksys::act::Actor* actor) {
    return actor->get68f() && int(actor->getWaterMaterialMaybe()) == ksys::phys::Material::Water &&
           ksys::phys::MaterialMask::getSubMaterialName(
               ksys::phys::Material::Water, actor->getWaterSubMaterialMaybe()) == "Water_Hot";
}

}  // namespace uking::act
