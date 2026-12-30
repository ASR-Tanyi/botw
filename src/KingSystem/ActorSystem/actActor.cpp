#include "KingSystem/ActorSystem/actActor.h"
#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <thread/seadThread.h>
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include "KingSystem/ActorSystem/actActorAtkBase.h"
#include "KingSystem/ActorSystem/actActorBoneControl.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorReactions.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actBoneHandleBase.h"
#include "KingSystem/ActorSystem/actIDropData.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"
#include "KingSystem/ActorSystem/actPlayerArmors.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Chemical/chmObjectSet.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/Ragdoll/physRagdollInstance.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physStaticCompoundMgr.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Resource/Actor/resResourceBoneControl.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGrab.h"
#include "KingSystem/Utils/Thread/MessageDispatcher.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace ksys::act {

namespace {
BaseProcLink sDummyBaseProcLink;

/// The argument of Actor::x_17.
struct UnkRequest {
    u32 type = 0;
    s32 core = sead::CoreInfo::getCurrentCoreId();
    void* _8 = nullptr;
    void* _10 = nullptr;
    void* _18 = nullptr;
};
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

int Actor::handleMessage(const Message* message) {
    const auto result = doHandleMessage_(*message);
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
        controller->setLinearVelocity(vel);
        controller->setAngularVelocity(ang_vel);
    }
}

phys::RigidBody* Actor::findPhysicsBody(const char* group_name, const char* body_name) const {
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

void Actor::job2_2() {
    if (mActorFlags2.isOn(ActorFlag2::_200) ||
        BaseProcMgr::instance()->getMode() != BaseProcMgr::Mode::_0) {
        return;
    }
    attentionStuff();
}

bool Actor::sub_71011C4EF4() {
    if (!_5b0)
        return false;

    do {
        auto* node = _5b0;
        _5b0 = node->next;
        delete node;
    } while (_5b0);
    return true;
}

bool Actor::sub_71011C5C4C() const {
    return mMapObject && mMapObject->getFlags0().isOn(map::Object::Flag0::_2);
}

void Actor::sub_71011C75D4() {
    if (!ActorSystem::instance()->get139())
        return;
    if (getCharacterController() || m31())
        _4f8 = 1.0f;
    else
        _4f8 = 10.0f;
}

void Actor::registerToEventFlowMgr() {
    if (!mEventFlowActorSlot)
        mEventFlowActorSlot = evt::Manager::instance()->getEventFlowMgr()->registerActor(this);
}

void Actor::afterUpdateState_() {
    BaseProc::afterUpdateState_();
    mActorFlags2Prev = mActorFlags2;
}

void Actor::setTransform(const sead::Vector3f* pos, const sead::Matrix33f* rotation,
                         const sead::Vector3f* scale) {
    if (pos)
        mMtx.setTranslation(*pos);

    if (rotation) {
        for (s32 i = 0; i < 3; ++i) {
            for (s32 j = 0; j < 3; ++j)
                mMtx(i, j) = (*rotation)(i, j);
        }
    }

    if (scale)
        mScale = *scale;

    setHomeMtx(mMtx);
}

void Actor::setMatrix(const sead::Matrix34f& mtx, const sead::Vector3f* scale) {
    mMtx = mtx;
    setHomeMtx(mtx);
    if (scale)
        mScale = *scale;
}

void Actor::setVelocity(const sead::Vector3f* vel, const sead::Vector3f* ang_vel) {
    if (!isInit() && !isSleep())
        return;

    if (vel)
        mVelocity = *vel;
    if (ang_vel)
        mAngVelocity = *ang_vel;
    else if (!vel)
        return;
    _68a = true;
}

bool Actor::sub_71011C7990() const {
    return !mSignals.isOn(0x2000);
}

void Actor::x_13() {
    if (mActorFlags.isOnBit(ActorFlag(0)))
        return;

    auto* body = getPhysicsMainBody();
    if (!body) {
        emitSignal(map::MapLinkDefType::Stable, true);
        return;
    }

    if (body->getRigidBodyAccessor().isVelocityGreaterEqual(0.1f)) {
        if (_683 <= 9)
            ++_683;
        else
            emitSignal(map::MapLinkDefType::Stable, true);
        return;
    }

    _683 = 0;
    emitSignal(map::MapLinkDefType::Stable, false);
}

bool Actor::checkFlag8() const {
    return mActorFlags.isOnBit(ActorFlag(8));
}

inline void Actor::searchBone(gsys::BoneAccessKey* key, const char* name) const {
    const sead::SafeString bone_name = name;
    if (mModel)
        *key = mModel->searchBone(bone_name);
}

// NON_MATCHING: the address of the first key is kept in a register
void Actor::initAttentionBoneKeys(bool a1) {
    res::ModelList::AttentionInfo info;
    if (!getAttentionInfo(&info)) {
        info.look_at_bone = nullptr;
        info.cursor_ai_info_base_bone = nullptr;
        info.cut_target_bone = nullptr;
        info.game_camera_bone = nullptr;
        info.bow_camera_bone = nullptr;
        info.at_obstacle_chk_bone = nullptr;
        info.attack_target_bone = nullptr;
    }

    mLookAtBoneKey.reset();
    if (info.look_at_bone)
        searchBone(&mLookAtBoneKey, info.look_at_bone);
    else
        searchBone(&mLookAtBoneKey, "Head");

    mCursorAIInfoBaseBoneKey.reset();
    if (info.cursor_ai_info_base_bone)
        searchBone(&mCursorAIInfoBaseBoneKey, info.cursor_ai_info_base_bone);
    else
        searchBone(&mCursorAIInfoBaseBoneKey, "Head");

    mCutTargetBoneKey.reset();
    if (info.cut_target_bone)
        searchBone(&mCutTargetBoneKey, info.cut_target_bone);
    else
        searchBone(&mCutTargetBoneKey, "Head");

    mGameCameraBoneKey.reset();
    if (info.game_camera_bone)
        searchBone(&mGameCameraBoneKey, info.game_camera_bone);

    mBowCameraBoneKey.reset();
    if (info.bow_camera_bone)
        searchBone(&mBowCameraBoneKey, info.bow_camera_bone);

    mAtObstacleChkBoneKey.reset();
    if (info.at_obstacle_chk_bone)
        searchBone(&mAtObstacleChkBoneKey, info.at_obstacle_chk_bone);
    else
        searchBone(&mAtObstacleChkBoneKey, "Head");

    mAttackTargetBoneKey.reset();
    if (info.attack_target_bone)
        searchBone(&mAttackTargetBoneKey, info.attack_target_bone);
}

void Actor::onDeleteRequested_(DeleteReason reason) {}

void Actor::onPreFadeOutDelete() {}

void Actor::onFadeOutSleep() {}

void Actor::m60() {}

void Actor::resetMubinBymlIter() {
    mMapObjIter = map::MubinIter();
}

BaseProc::PreDeletePrepareResult Actor::prepareForPreDelete_() {
    unlinkPlacementObj();
    return PreDeletePrepareResult::Done;
}

void Actor::destruct_(int should_destruct) {
    BaseProc::destruct_(should_destruct);
}

void Actor::nullsub_4648() {}

void Actor::setPhysicsMtx(const sead::Matrix34f& mtx) {
    if (!mPhysicsMtx)
        return;
    *mPhysicsMtx = mtx;
    mActorFlags.setBit(ActorFlag(2));
}

void Actor::setHomeMtx(const sead::Matrix34f& mtx) {
    if (mFieldBodyGroup) {
        mHomeMtx = phys::System::instance()->getStaticCompoundMgr()->getInvTransformedMatrix(
            mFieldBodyGroup, mtx);
    } else {
        mHomeMtx = mtx;
    }
}

void Actor::sub_71011C8BA4(u32 value) {
    if (!isInit() && !isSleep())
        return;
    if (mRootAi)
        mRootAi->setI(value);
}

void Actor::setFlag0x40() {
    if (isInit())
        mActorFlags.setBit(ActorFlag(6));
}

void Actor::updateVelocityStuff() {
    constexpr f32 dt = 1.0f / 30.0f;

    if (auto* controller = getCharacterController()) {
        if (!controller->isAddedToWorld())
            return;
        controller->getLinearVelocity(&mVelocity);
        mVelocity = mVelocity * dt;
        controller->getAngularVelocity(&mAngVelocity);
        mAngVelocity = mAngVelocity * dt;
        return;
    }

    if (phys::RigidBody* body = mMainBody) {
        if (!body->isAddedToWorld())
            return;
        body->getLinearVelocity(&mVelocity);
        mVelocity = mVelocity * dt;
        body->getAngularVelocity(&mAngVelocity);
        mAngVelocity = mAngVelocity * dt;
    }
}

void Actor::x_15(void* a1, void* a2) {
    UnkRequest request;
    request.type = 0;
    request._10 = a1;
    request._18 = a2;
    x_17(&request);
}

void Actor::sub_71011C98F8() {
    UnkRequest request;
    request.type = 2;
    request._8 = nullptr;
    request._10 = nullptr;
    request._18 = nullptr;
    x_17(&request);
}

void Actor::sub_71011C9964(Actor* other) {
    UnkRequest request;
    request.type = 3;
    request._8 = other->_1a0;
    x_17(&request);
}

void Actor::x_14(bool a1) {
    const bool on = a1 | mActorFlags.isOnBit(ActorFlag(43));
    if (on)
        mActorFlags2.set(ActorFlag2::_400);
    else if (mActorFlags2.isOn(ActorFlag2::_400))
        mActorFlags2.reset(ActorFlag2::_400);
    else
        return;

    if (mPhysics) {
        mPhysics->setFixedAndPreserveImpulse(
            phys::Fixed{on},
            phys::MarkLinearVelAsDirty{evt::Manager::instance()->get1d2f8() < 2});
        updateVelocityStuff();
    }
    m43(on);
    if (_6b8)
        _6b8->sub_7100EBBCB8(on);
}

as::ASList* Actor::getASListIfValid() const {
    return mASList == &as::ASList::sDummyInstance ? nullptr : mASList;
}

bool Actor::m120(const char* animation) {
    if (auto* as_list = getASListIfValid())
        as_list->startAnimationMaybe(-1.0f, -1.0f, animation, 0, 0, true);
    return false;
}

bool Actor::m121() {
    auto* as_list = getASListIfValid();
    return !as_list || as_list->isFinishedMaybe(0, 0);
}

sead::Matrix34f Actor::m122() {
    if (mModel)
        return mModel->getMatrix();
    return sead::Matrix34f::ident;
}

bool Actor::deleteAndEmit(int emit_type) {
    if (isDeletedOrDeleting() || _687)
        return false;
    if (!deleteLater(DeleteReason::_0))
        return false;
    emitSignalsOrDisappearEffectForDelete(emit_type);
    return true;
}

void Actor::updatePhysicsMtx() {
    auto* physics = mPhysics;
    if (!physics)
        return;

    auto* controller = physics->getCharacterController();
    phys::RigidBody* main_body = mMainBody;

    if (mModelBindInfo) {
        if (mModelBindInfo->m6(this)) {
            physics->setFlag2();
            mModelBindInfo->m9(this);
        } else if (mModelBindInfo->m8(this)) {
            physics->clothVisibleStuff();
            mModelBindInfo->m9(this);
        }
    }

    sead::Matrix34f mtx;
    if (controller) {
        m41(&mtx);
    } else if (main_body) {
        main_body->getTransform(&mtx);
    } else if (auto* body = static_cast<phys::RigidBody*>(physics->sub_7100FBAEDC(0, 0))) {
        body->getTransform(&mtx);
    }
    physics->sub_7100FBBEC4(mtx, mScale.x);
}

bool Actor::areMtxAndHomeMtxPosDesynced() const {
    sead::Vector3f home_pos;
    getHomePos(&home_pos);
    return (home_pos - mMtx.getTranslation()).squaredLength() > 0.5f;
}

bool Actor::sub_71011CBC28() const {
    return mActorFlags.isOnBit(ActorFlag(10)) || mFadeOutDeleteType == 2;
}

void Actor::clearFadeInCreate() {
    if (mFadeOutDeleteType == 0) {
        mStartModelOpacity = 1.0f;
        _68e = true;
        _4f8 = 0.0f;
    }
    mNoFadeInCreate = true;
}

void Actor::fadeOutSleep(SleepWakeReason reason) {
    if (isDeletedOrDeleting())
        return;

    if (mFadeOutSleepFlags.setBitOn(u32(reason)))
        onFadeOutSleep();

    if (isSleep() || mStateFlags.isOn(StateFlags::RequestWakeUp))
        sleep(reason);
}

void Actor::fadeInWakeUp(SleepWakeReason reason) {
    if (isDeletedOrDeleting())
        return;

    if (mFadeOutSleepFlags.setBitOff(u32(reason)))
        m60();

    if (isSleep() || mStateFlags.isOn(StateFlags::RequestSleep))
        wakeUp(reason);
}

inline void Actor::onDeleted(int type) {
    if (!mMapObject)
        return;

    const bool x = type == 2 || type == 3;
    if ((x && !mMapObject->getFlags0().isOn(map::Object::Flag0::_400)) ||
        (!isCalc() && !mMapObject->getFlags0().isOn(map::Object::Flag0::_400))) {
        mMapObject->setFlags0(map::Object::Flag0::_200);
        if (auto* mgr = map::PlacementMgr::instance())
            mgr->auto19(mMapObject);
    }
}

void Actor::deleteIfDeleteType2() {
    if (mFadeOutDeleteType != 2)
        return;

    const int type = mFadeOutDeleteType;
    if (deleteLater(DeleteReason::_0))
        onDeleted(type);
}

bool Actor::handleFadeoutDelete(DeleteReason reason) {
    const int state = mFadeOutDeleteType;
    const bool x = state == 1 || state == 3;
    if (state == 4) {
        if (mFadeOutDeleteType.compareExchange(4, 1))
            emitSignalsOrDisappearEffectForDelete(0);
    } else if (state == 5) {
        if (mFadeOutDeleteType.compareExchange(5, 1)) {
            emitDeadUpLifeZeroAndSetRevival();
            if (mMapObject && mMapObject->getLinkData())
                mMapObject->getLinkData()->x_5();
        }
    } else if (!x) {
        if (state != 2)
            return false;
        if (mMapObject && mMapObject->getLinkData())
            mMapObject->getLinkData()->deleteEachActorIfDeleteType2();
        return true;
    }

    const int type = mFadeOutDeleteType;
    if (deleteLater(reason))
        onDeleted(type);
    return true;
}

void Actor::emitSignalsOnDeleteForAreaOrTag() {
    if (!mActorParam || !isAreaOrLinkTagOrOtherTag(mActorParam->getProfile()))
        return;

    emitSignal(map::MapLinkDefType::BasicSig, false);
    emitSignal(map::MapLinkDefType::AxisX, false);
    emitSignal(map::MapLinkDefType::AxisY, false);
    emitSignal(map::MapLinkDefType::AxisZ, false);
    emitSignal(map::MapLinkDefType::NAxisX, false);
    emitSignal(map::MapLinkDefType::NAxisY, false);
    emitSignal(map::MapLinkDefType::NAxisZ, false);
    emitSignal(map::MapLinkDefType::GimmickSuccess, false);
    emitSignal(map::MapLinkDefType::VelocityControl, false);
    emitSignal(map::MapLinkDefType::Remains, false);
}

void Actor::attentionStuff() {
    auto* attention = mAttention;
    if (!attention)
        return;

    attention->updateCheckMtx();
    if (_689)
        return;

    if (mMapObject && mMapObject->getLinkData() &&
        mMapObject->getLinkData()->mLinksToSelf.checkLink(map::MapLinkDefType::Freeze, false)) {
        return;
    }

    if (_598 && _598->_8.isOnBit(10))
        return;

    if (!mActorFlags2.isOn(ActorFlag2::_40)) {
        attention->calc();
        return;
    }

    const s32 num_clients = attention->getNumClients();
    for (s32 i = 0; i < num_clients; ++i) {
        auto* client = attention->getClient(i);
        if (client->getAttType() == AttType(2) || client->getAttType() == AttType(1))
            client->calc();
    }
}

void Actor::sub_71011CED70(gsys::Model* model) {
    const u32 flags = mStasisFlags.getDirect();
    gfx::UkingModelRenderOptionsMgr::instance()->sub_7100F1D058(model, flags);
    gfx::UkingModelRenderOptionsMgr::instance()->sub_7100F1C77C(
        model, (flags & 0xffff8fff) == 0 ? nullptr : &mUnk1);
}

void Actor::sendMessage(const MesTransceiverId& dest, const MessageType& type, void* user_data,
                        bool ack) {
    mMsgTransceiver.sendMessage(dest, type, user_data, ack);
}

void Actor::m110(f32* a1, s32* a2) {
    *a1 = 0.2f;
    *a2 = 0;
}

void Actor::m111(f32* a1, s32* a2) {
    *a1 = 0.2f;
    *a2 = 2;
}

void Actor::m112(f32* a1, s32* a2) {
    *a1 = 0.01f;
    *a2 = 1;
}

void Actor::m113(f32* a1, s32* a2) {
    *a1 = 0.01f;
    *a2 = 2;
}

void Actor::updateModelOpacity() {
    if (!_68e)
        return;

    const f32 opacity = m139();
    if (auto* model = mModel) {
        const bool fading = mStartModelOpacity < 1.0f && !mActorFlags.isOnBit(ActorFlag(33));
        gfx::UkingModelRenderOptionsMgr::instance()->setOpacity(model, opacity, fading);
    }
    m61(opacity);
    _68e = false;
}

f32 Actor::m139() {
    return _4f0 * mStartModelOpacity * _4e8;
}

void Actor::decrementSkipJobPushTimer() {
    if (mSkipJobPushTimer != 0)
        --mSkipJobPushTimer;
}

bool Actor::sub_71011CDDCC() const {
    if (mSkipJobPushTimer == 0 && !_1a0) {
        if (!mMapObject || !mMapObject->getFlags0().isOn(map::Object::Flag0::_20000))
            return true;
    }
    return false;
}

bool Actor::shouldSkipJobPush_(JobType type) {
    if (mActorFlags.isOnBit(ActorFlag(24)) || isDeleteRequested())
        return type != JobType::Calc4;

    bool x;
    if (_1a0 || (mMapObject && mMapObject->getFlags0().isOn(map::Object::Flag0::_20000)))
        x = true;
    else
        x = false;
    if (type == JobType::PreCalc && (x || mActorFlags2.isOn(ActorFlag2::_100)))
        mActorFlags.resetBit(ActorFlag(50));

    if (mActiveActorListNode.isLinked() || x)
        return false;
    if (mSkipJobPushTimer != 0)
        return false;
    return !mActorFlags2.isOn(ActorFlag2::_100);
}

void Actor::onJobPush2_(JobType type) {
    switch (type) {
    case JobType::PreCalc:
        deleteIfPlacementStuff();
        decrementSkipJobPushTimer();
        if (shouldSkipJobPush(JobType::PreCalc)) {
            x_14(true);
            handleModelFadeInOutAndFadeDelete();
        }
        break;
    case JobType::Calc1:
        shouldSkipJobPush(JobType::Calc1);
        break;
    case JobType::Calc4:
        if (mXLink)
            mXLink->setFlag8(!mActorFlags.isOnBit(ActorFlag(24)));
        break;
    default:
        break;
    }
}

void Actor::onJobPush1_(JobType type) {
    if (type != JobType::PreCalc)
        return;
    mActorFlags.changeBit(
        ActorFlag(63),
        evt::Manager::instance()->someWeirdHardcodedCheck_KorokOrGanonOrBowling(this));
}

void Actor::x_16() {
    handleModelFadeInOutAndFadeDelete();
    checkDeleteDistanceAndDeleteIfNeeded();
}

void Actor::set6f0(f32 value) {
    _6f0 = value;
}

void Actor::x_5() {
    auto* atk = getAtk();
    if (!atk)
        return;
    atk->collectAttackHits();
    if (atk->hasSensorAttackInfo() || atk->hasAttackInfo())
        m107();
}

bool Actor::sub_71011CEA90() const {
    if (!mPhysics)
        return false;
    auto* ragdoll = mPhysics->getRagdollInstance();
    return ragdoll && ragdoll->getWorldState() == phys::RagdollInstance::WorldState::AddedToWorld;
}

bool Actor::shouldClearStateFlag4000_() {
    return true;
}

bool Actor::getAttentionInfo(res::ModelList::AttentionInfo* info) const {
    if (!mActorParam)
        return false;
    auto* model_list = mActorParam->getRes().mModelList;
    return model_list && model_list->getAttentionInfo(info);
}

void Actor::m75() {
    if (mXLink)
        mXLink->calcMaybe();
}

void Actor::m88() {
    if (mAttention)
        mAttention->calcAttPos(&mPreviousPos);
    else if (!x_18(&mPreviousPos))
        mMtx.getTranslation(mPreviousPos);
}

void Actor::m89() {
    res::ModelList::AttentionInfo info;
    const bool has_info = getAttentionInfo(&info);
    const sead::Vector3f offset = has_info ? info.look_at_offset : sead::Vector3f::zero;
    x_0(mLookAtBoneKey, offset, has_info, &mPreviousPos2);
}

void Actor::updateMainBodyCenter() {
    if (auto* body = getPhysicsMainBody()) {
        sead::BoundBox3f aabb(sead::Vector3f::zero, sead::Vector3f::ones);
        body->getAabbInLocal(&aabb);
        aabb.getCenter(&mMainBodyCenter);
    } else {
        // XXX: this should probably be mMainBodyCenter.
        mMtx.getTranslation(mTgtBodyCenter);
    }
}

inline void Actor::updateTgtBodyCenter() {
    if (phys::RigidBody* body = mTgtBody) {
        sead::BoundBox3f aabb(sead::Vector3f::zero, sead::Vector3f::ones);
        body->getAabbInLocal(&aabb);
        aabb.getCenter(&mTgtBodyCenter);
    } else {
        mMtx.getTranslation(mTgtBodyCenter);
    }
}

void Actor::initDropData() {
    auto* drop_data = getDropData();
    if (!drop_data)
        return;

    auto* preloaded = getDropData();
    if (preloaded && mActorFlags.isOnBit(ActorFlag(25))) {
        preloaded->resetPreloadActorsMaybe(this);
        mActorFlags.resetBit(ActorFlag(25));
        drop_data->initFromActor(this);
        drop_data->clearFlags();

        auto* data = getDropData();
        if (data && !mActorFlags.isOnBit(ActorFlag(25)) && data->preloadDropsMaybe(this))
            mActorFlags.setBit(ActorFlag(25));
    } else {
        drop_data->initFromActor(this);
        drop_data->clearFlags();
    }
}

bool Actor::sub_71011D55A8(void* data, sead::Heap* heap) {
    auto* node = new (heap) Unk5;
    if (!node)
        return false;
    node->data = data;
    node->next = _5b0;
    _5b0 = node;
    return true;
}

void Actor::sub_71011D57A8() {
    if (isDeleting())
        return;
    if (auto* as_list = getASListIfValid())
        as_list->sub_710115C92C();
    mModel->destroyAnimation();
}

bool Actor::getBoneWorldMtx(sead::Matrix34f* mtx, const sead::SafeString& bone_name) const {
    if (!mModel)
        return false;
    const auto key = mModel->searchBone(bone_name);
    if (!key.isValid() || !mModel)
        return false;
    mModel->getUnits()
        .unsafeAt(key.model_unit_index)
        ->mModelUnit->getBoneWorldMatrix(mtx, key.bone_index);
    return true;
}

void Actor::m68() {
    if (auto* as_list = getASListIfValid())
        as_list->sub_710115CA28();

    _68e = true;
    updateModelOpacity();

    res::ModelList::AttentionInfo info;
    if (!getAttentionInfo(&info)) {
        info.look_at_bone = nullptr;
        info.cut_target_bone = nullptr;
        info.game_camera_bone = nullptr;
        info.bow_camera_bone = nullptr;
        info.at_obstacle_chk_bone = nullptr;
        info.attack_target_bone = nullptr;
    }
    initAttentionBoneKeys(false);
}

void Actor::getHomeMtx(sead::Matrix34f* mtx) const {
    if (mFieldBodyGroup) {
        *mtx = phys::System::instance()->getStaticCompoundMgr()->getTransformedMatrix(
            mFieldBodyGroup, mHomeMtx);
    } else {
        *mtx = mHomeMtx;
    }
}

void Actor::getHomePos(sead::Vector3f* pos) const {
    if (mFieldBodyGroup) {
        sead::Vector3f home_pos;
        mHomeMtx.getTranslation(home_pos);
        *pos = phys::System::instance()->getStaticCompoundMgr()->getTransformedPos(mFieldBodyGroup,
                                                                                   home_pos);
    } else {
        mHomeMtx.getTranslation(*pos);
    }
}

void Actor::setMtxAndScale(const u32& hash_id, const sead::Matrix34f& mtx,
                           const sead::Vector3f& scale,
                           phys::StaticCompoundRigidBodyGroup* const& field_body_group) {
    mHashId = hash_id;
    mFieldBodyGroup = field_body_group;
    if (field_body_group) {
        mMtx = phys::System::instance()->getStaticCompoundMgr()->getTransformedMatrix(
            field_body_group, mtx);
    } else {
        mMtx = mtx;
    }
    mScale = scale;
    mHomeMtx = mtx;
}

void Actor::actorPhysicsSetFlag2() {
    if (mPhysics)
        mPhysics->setFlag2();
}

void Actor::onAiEnter(const char* name, const char* context) {
    if (mXLink)
        mXLink->prepareAIChangeMaybe();
    mActorEditorNode.onAiEnter();
}

void Actor::emitDeadUpLifeZeroAndSetRevival() {
    emitSignal(map::MapLinkDefType::DeadUp, true);
    emitSignal(map::MapLinkDefType::LifeZero, true);
    if (mMapObject)
        mMapObject->setFlags0(map::Object::Flag0::_100000);
    if (mMapObject)
        mMapObject->setRevivalFlagValueIf(map::ActorData::Flag::RevivalEnable, true);
}

void Actor::killWithDropsAndEffects(int emit_type) {
    if (isDeletedOrDeleting())
        return;
    createDrops(1, false);
    deleteAndEmit(emit_type);
}

bool Actor::isWaitRevivalForUsed() const {
    return mMapObject && mMapObject->checkRevivalFlag(map::ActorData::Flag::RevivalForUsed);
}

void Actor::setRevivalFlagForUsed(bool used) {
    if (mMapObject)
        mMapObject->setRevivalFlagValueIf(map::ActorData::Flag::RevivalForUsed, used);
}

bool Actor::isWaitRevivalForDrop() const {
    return mMapObject && mMapObject->checkRevivalFlag(map::ActorData::Flag::RevivalForDrop);
}

void Actor::setRevivalFlagForDrop(bool dropped) {
    if (mMapObject)
        mMapObject->setRevivalFlagValueIf(map::ActorData::Flag::RevivalForDrop, dropped);
}

void Actor::sub_71011D75CC() {
    const bool processing = MessageDispatcher::instance()->isProcessingOnCurrentThread();
    auto& transceiver = ActorSystem::instance()->getMessageTransceiver();
    if (processing) {
        transceiver.sendMessageOnProcessingThread(*mMsgTransceiver.getId(), MessageType(0x3000012),
                                                  nullptr, true);
    } else {
        transceiver.sendMessage(*mMsgTransceiver.getId(), MessageType(0x3000012), nullptr, true);
    }
}

void Actor::sub_71011D7650(BaseProc* proc) {
    const bool processing = MessageDispatcher::instance()->isProcessingOnCurrentThread();
    auto& transceiver = ActorSystem::instance()->getMessageTransceiver();
    if (processing) {
        transceiver.sendMessageOnProcessingThread(*mMsgTransceiver.getId(), MessageType(0x3000013),
                                                  reinterpret_cast<void*>(proc->getId()), true);
    } else {
        transceiver.sendMessage(*mMsgTransceiver.getId(), MessageType(0x3000013),
                                reinterpret_cast<void*>(proc->getId()), true);
    }
}

void Actor::sub_71011D76E0(const ActorLinkConstDataAccess& accessor) {
    const bool processing = MessageDispatcher::instance()->isProcessingOnCurrentThread();
    auto& transceiver = ActorSystem::instance()->getMessageTransceiver();
    if (processing) {
        transceiver.sendMessageOnProcessingThread(*mMsgTransceiver.getId(), MessageType(0x3000013),
                                                  reinterpret_cast<void*>(accessor.getId()), true);
    } else {
        transceiver.sendMessage(*mMsgTransceiver.getId(), MessageType(0x3000013),
                                reinterpret_cast<void*>(accessor.getId()), true);
    }
}

bool Actor::sub_71011D7790() const {
    return mActorFlags.isOnBit(ActorFlag(10)) && !mActorFlags2.isOn(ActorFlag2::_8000);
}

void Actor::onSleepRequested_(SleepWakeReason reason) {
    if (auto* weapons = getWeapons())
        weapons->sleepWeapons(reason);
    if (auto* parts = getArmors())
        parts->sleep(reason);
}

void Actor::onWakeUpRequested_(SleepWakeReason reason) {
    if (auto* weapons = getWeapons())
        weapons->wakeUpWeapons(reason);
    if (auto* parts = getArmors())
        parts->wakeUp(reason);
}

phys::RigidBody* Actor::getPhysicsMainBody() const {
    if (mPhysics) {
        if (auto* controller = mPhysics->getCharacterController()) {
            if (auto* body = controller->getRigidBody())
                return body;
        }
    }
    return mMainBody;
}

phys::NavMeshCharacter* Actor::getNavMeshCharacter() {
    return mPhysics ? mPhysics->getNavMeshCharacter() : nullptr;
}

void Actor::m41(sead::Matrix34f* mtx) {
    getCharacterController()->getTransform(mtx);
}

void Actor::m44(phys::NavMeshCharacter* character) {
    auto* controller = getCharacterController();
    if (!controller)
        return;

    sead::Matrix34f mtx;
    controller->getTransform(&mtx);
    const auto pos = controller->getPosition();
    const auto& front_dir = controller->getFrontDir();
    const auto velocity = controller->getLinearVelocity();
    character->sub_7100F76380(pos, front_dir, velocity, mtx.getBase(2));
}

f32 Actor::getDepthInWater() const {
    if (mPhysics) {
        auto* controller = mPhysics->getCharacterController();
        if (controller && controller->isInWaterMaybe())
            return controller->getDepthInWater();
    }
    return -1.0f;
}

void Actor::sub_71011D7E24() {
    auto* physics = mPhysics;
    if (!physics)
        return;
    if (auto* ragdoll = physics->getRagdollInstance()) {
        ragdoll->changeWorldState(phys::RagdollInstance::WorldState::AddedToWorld);
        physics->changeRagdollControllerMaybe(true);
    }
}

void Actor::sub_71011D7E68() {
    auto* physics = mPhysics;
    if (!physics)
        return;
    if (auto* ragdoll = physics->getRagdollInstance()) {
        ragdoll->changeWorldState(phys::RagdollInstance::WorldState::NotAddedToWorld);
        physics->changeRagdollControllerMaybe(false);
    }
}

bool Actor::x_20(phys::RigidBody* body) const {
    return body && mPhysics && mPhysics->sub_7100FBE184(body);
}

void Actor::updateBodyCenter(phys::RigidBody* body) {
    if (!body)
        return;
    if (getPhysicsMainBody() == body)
        updateMainBodyCenter();
    if (mTgtBody == body)
        updateTgtBodyCenter();
}

BoneControl* Actor::getBoneControlImpl() const {
    return mBoneControl ? mBoneControl->getControl() : nullptr;
}

BoneControlSpine* Actor::getBoneControlSpine() const {
    if (!mBoneControl)
        return nullptr;
    auto* control = mBoneControl->getControl();
    return control ? &control->getSpine() : nullptr;
}

const Chemical* Actor::x_4(s32 idx) const {
    const chm::ObjectSet* objects = mChemical;
    return objects ? objects->getObject(idx) : nullptr;
}

Chemical* Actor::sub_71011D8A44(s32 idx) const {
    return mChemical ? mChemical->getObject(idx) : nullptr;
}

Chemical* Actor::sub_71011D8A54(const sead::SafeString& name) const {
    return mChemical ? mChemical->findObject(name) : nullptr;
}

Chemical* Actor::getChemicalStuff() {
    const chm::ObjectSet* objects = mChemical;
    if (objects && objects->getNumObjects() > 0 && objects->getObject(0))
        return const_cast<Chemical*>(objects->getObject(0));
    return nullptr;
}

void Actor::setIgnoreChemicalElements(bool ignore) {
    if (auto* chemical = getChemicalStuff())
        chemical->sub_7100D90F60(ignore);
}

void Actor::resetPlacementObj() {
    if (mMapObject) {
        [[maybe_unused]] const bool flag_800 =
            mMapObject->getFlags0().isOn(map::Object::Flag0::_800);
        mMapObject->resetFlags0(map::Object::Flag0::_800);
        mMapObject = nullptr;
        ActorSystem::instance()->registerActorThatLostPlacementObj(this);
    }
    mMapObjIter = map::MubinIter();
    onPlacementObjReset();
}

void Actor::m118(bool on) {
    if (mXLink && on != mActorFlags.isOnBit(ActorFlag(24)))
        mXLink->sub_71012311D8(on);
    mActorFlags.changeBit(ActorFlag(24), on);

    if (mReactions)
        mReactions->sub_7101287410();
    if (mPhysics)
        mPhysics->clearFlag400000(on);
    if (auto* character = getNavMeshCharacter())
        character->setFlag1000000(on);
    if (on && mChemical)
        mChemical->stopEffects();
}

void Actor::m107() {
    mSkipJobPushTimer = 2;
    if (_598)
        _598->sub_710125122C();
}

bool Actor::initPhysicsConstraints(sead::Heap* heap) {
    if (!mPhysics)
        return false;

    mPhysics->setFlag100000(mMapObject && mMapObject->getFlags().isOn(map::Object::Flag::_2000));
    if (!mPhysics->setModel(mModel, heap, mScale.x)) {
        delete mPhysics;
        mPhysics = nullptr;
        return false;
    }

    if (!getCharacterController() && mPhysics->sub_7100FBDE90(mMainBody) &&
        mMainBody->getMotionType() == phys::MotionType::Keyframed) {
        mActorFlags.setBit(ActorFlag(3));
    } else {
        mActorFlags.resetBit(ActorFlag(3));
    }
    return mConstraints.initialize(this, heap);
}

bool Actor::sub_71011D8F44() {
    return isSpecialJobType(JobType(BaseProcMgr::getConstant0()));
}

bool Actor::m53() {
    return false;
}

bool Actor::getChemicalPos(sead::Vector3f* pos, Chemical* chemical) {
    if (getChemicalStuff() != chemical)
        *pos = chemical->getHolder()->getPosition();
    else
        mMtx.getTranslation(*pos);
    return true;
}

bool Actor::isInSameGenGroupMaybe(const Actor* other) const {
    if (!other)
        return false;
    if (!mMapObject || !mMapObject->getLinkData())
        return false;
    return mMapObject->getLinkData()->isInGenGroupMaybe(other->mMapObject);
}

bool Actor::sub_71011DA808(const ActorLinkConstDataAccess& accessor) const {
    if (!mMapObject || !mMapObject->getLinkData())
        return false;
    return mMapObject->getLinkData()->sub_7100D4EF30(accessor);
}

void Actor::setModelBindInfo(ActorBind* info) {
    if (!mActorFlags.isOnBit(ActorFlag(5)))
        mModelBindInfo = info;
}

void Actor::resetModelBindInfo(ActorBind* info) {
    if (!mActorFlags.isOnBit(ActorFlag(5)))
        mModelBindInfo = nullptr;
}

void Actor::addBoneHandle(BoneHandleBase* handle, bool sorted) {
    if (mModel)
        handle->bind(&mBoneHandles, mModel, sorted);
}

void Actor::removeBoneHandle(BoneHandleBase* handle) {
    handle->unbind(&mBoneHandles);
}

const sead::Vector3f& Actor::getPreviousPos() const {
    return mPreviousPos;
}

void Actor::setMtx(const sead::Matrix34f& mtx, bool set_directly, bool a3) {
    if (set_directly) {
        mMtx = mtx;
        if (mModel)
            mModel->setMatrix(mtx);
    } else {
        setPhysicsMtx(mtx);
    }

    auto* physics = mPhysics;
    auto* controller = getCharacterController();
    phys::RigidBody* body = mMainBody;
    if (controller) {
        controller->setTransform(mtx);
    } else if (body ||
               (physics && (body = static_cast<phys::RigidBody*>(physics->sub_7100FBAEDC(0, 0))))) {
        body->setTransform(mtx, phys::PropagateToLinkedMotions{true});
    }

    m42(mtx);
    if (a3 && physics) {
        physics->setFlag2();
        physics->clothVisibleStuff_0(-2);
    }
}

bool Actor::m86() {
    if (mActorFlags2.isOn(ActorFlag2::_40))
        return false;
    if (mActorFlags.isOffBit(ActorFlag(63)))
        return true;
    return mActorFlags2.isOn(ActorFlag2::_200);
}

void Actor::addBodiesToWorld(const sead::BitFlag8& flags) {
    if (flags.isOn(1) && mPhysics) {
        if (auto* body = static_cast<phys::RigidBody*>(mPhysics->sub_7100FBAEDC(0, 0)))
            body->addToWorld();
    }

    if (flags.isOn(4)) {
        if (phys::RigidBody* body = mMainBody)
            body->addToWorld();
    }

    if (flags.isOn(8)) {
        if (auto* controller = getCharacterController())
            controller->addToWorld();
    }
}

bool Actor::isMainBodyFixedMaybe() const {
    if (mPhysics && (mPhysics->getCharacterController() || mPhysics->getClothSet()))
        return false;
    return mMainBody && mMainBody->getMotionType() == phys::MotionType::Fixed;
}

bool Actor::isStruckByLightning() {
    auto* chemical = getChemicalStuff();
    return chemical && chemical->checkFlagsBC(8);
}

bool Actor::sendMessageOnProcessingThread(const MesTransceiverId& dest, const MessageType& type,
                                          void* user_data, bool ack) {
    return mMsgTransceiver.sendMessageOnProcessingThread(dest, type, user_data, ack);
}

bool Actor::sendMessage(IMessageBroker& broker, const MessageType& type, void* user_data,
                        bool ack) {
    return mMsgTransceiver.sendMessage(broker, type, user_data, ack);
}

s32 Actor::getMaxLife() {
    return getMaxHp_();
}

void Actor::setWaterMaterialMaybe(s32 material, s32 sub_material) {
    _6fc = material;
    _700 = sub_material;
}

void Actor::setFlag1() {
    mActorFlags.setBit(ActorFlag(1));
}

void Actor::logForEditor(const sead::SafeString& system, const sead::SafeString& message) const {
    mActorEditorNode.log(system, message);
}

bool Actor::isEditorNodeConnected() const {
    return mActorEditorNode.isConnected();
}

void Actor::m143() {
    _7d8 = true;
    ActorEditorNode::ConnectArg arg;
    arg.actor_name = getName();
    arg.actor_id = getId();
    arg.root_ai = mRootAi;
    mActorEditorNode.connect(arg);
}

void Actor::m144() {
    _7d8 = false;
    mActorEditorNode.disconnect();
}

const sead::SafeString& Actor::getGrabNode(s32 slot) const {
    auto* gparam = mActorParam->getRes().mGParamList;
    if (!gparam)
        return sead::SafeString::cEmptyString;
    auto* grab = gparam->getGrab();
    if (!grab)
        return sead::SafeString::cEmptyString;

    switch (slot) {
    case 0:
        return grab->mSlot0Node.ref();
    case 1:
        return grab->mSlot1Node.ref();
    case 2:
        return grab->mSlot2Node.ref();
    case 3:
        return grab->mSlot3Node.ref();
    case 4:
        return grab->mSlot4Node.ref();
    case 5:
        return grab->mSlot5Node.ref();
    default:
        return sead::SafeString::cEmptyString;
    }
}

const sead::SafeString& Actor::getHeadBoneNameMaybe() const {
    auto* bone_control = mActorParam->getRes().mBoneControl;
    if (!bone_control)
        return sead::SafeString::cEmptyString;
    const auto& spine = bone_control->getSpine();
    const s32 idx = spine.spineNodeNum.ref() - 1;
    if (idx < 0)
        return sead::SafeString::cEmptyString;
    return spine.spineNodes[idx].boneName.ref();
}

phys::RagdollInstance* Actor::getRagdollInstance() {
    return mPhysics ? mPhysics->getRagdollInstance() : nullptr;
}

Actor* Actor::m31() {
    if (mActorFlags.isOnBit(ActorFlag(5)) && mModelBindInfo)
        return mModelBindInfo->getActor(this);
    return nullptr;
}

bool Actor::sub_71011DB30C() const {
    return _598 && _598->_8.isOnBit(11);
}

void Actor::setModelDrawDisabled(bool disabled) {
    mActorFlags2.change(ActorFlag2::_20, disabled);
    if (mXLink)
        mXLink->setFlag80000(!disabled);
}

phys::RigidBody* Actor::setMainBody(phys::RigidBody* body) {
    if (body->isSensor())
        return nullptr;
    if (!mPhysics || !mPhysics->containsRigidBody(body))
        return nullptr;
    return mMainBody.exchange(body);
}

phys::RigidBody* Actor::setTgtBody(phys::RigidBody* body) {
    if (!body->isSensor())
        return nullptr;
    if (!mPhysics || !mPhysics->containsRigidBody(body))
        return nullptr;
    return mTgtBody.exchange(body);
}

void Actor::nullsub_4649() {}

using MessageProcList = sead::FixedPtrArray<BaseProc, 256>;
sead::SafeArray<MessageProcList, 3> sMessageProcLists;

bool addProcToMessageListMaybe(BaseProc* proc, s32 list_idx) {
    auto& list = sMessageProcLists[list_idx];
    if (list.indexOf(proc) >= 0)
        return false;
    list.pushBack(proc);
    return true;
}

void Actor::sendMessageToLinkedActors(s32 list_idx, MessageTransceiverBase* sender, u32 link_arrays,
                                      u32 directions, MessageType type, void* user_data,
                                      const sead::SafeString* name) {
    if (!mMapObject || !mMapObject->getLinkData())
        return;
    if (!addProcToMessageListMaybe(this, list_idx))
        return;

    if (!name || *name == getName())
        sender->sendMessage(*getMesTransceiverId(), type, user_data, true);

    mMapObject->getLinkData()->sendMessageToLinkedActors(list_idx, sender, link_arrays, directions,
                                                         type, user_data, name);
}

}  // namespace ksys::act
