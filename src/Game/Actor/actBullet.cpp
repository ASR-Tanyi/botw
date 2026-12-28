#include "Game/Actor/actBullet.h"
#include <gsys/gsysModel.h>
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSensorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActorLimiter.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceActorLink.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectBullet.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::act {

namespace {

template <typename T, ksys::AIDefParamType Type>
void setMapUnitParam(const ksys::act::ActorLinkConstDataAccess& accessor,
                     const sead::SafeString& key, const T& value, ksys::act::BaseProc* user) {
    if (auto* bullet = Bullet::getLinkedBullet(accessor, user))
        bullet->getRootAi()->getMapUnitParams().setAITreeVariable(key, Type, value);
}

template <typename T, ksys::AIDefParamType Type>
void setAITreeParam(const ksys::act::ActorLinkConstDataAccess& accessor,
                    const sead::SafeString& key, const T& value, ksys::act::BaseProc* user) {
    if (auto* bullet = Bullet::getLinkedBullet(accessor, user))
        bullet->getRootAi()->getAiTreeParams().setAITreeVariable(key, Type, value);
}

}  // namespace

BulletShootParams& BulletShootParams::operator=(const BulletShootParams& other) {
    pos = other.pos;
    _c = other._c;
    _18 = other._18;
    _24 = other._24;
    _30 = other._30;
    _34 = other._34;
    _38 = other._38;
    _3c = other._3c;
    _44 = other._44;
    _48 = other._48;
    _49 = other._49;
    _4a = other._4a;
    _4b = other._4b;
    _4d = other._4d;
    _4e = other._4e;
    _50 = other._50;
    _58 = other._58;
    _64 = other._64;
    _70 = other._70;
    return *this;
}

ksys::act::BaseProc* Bullet::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) Bullet(arg);
}

inline Bullet::Bullet(const CreateArg& arg) : DynamicActor(arg) {
    _cc4.makeZero();
}

Bullet::~Bullet() = default;

inline bool Bullet::isArrow() const {
    const auto* link = getParam()->getRes().mActorLink;
    return link && link->hasTag(ksys::act::tags::Arrow);
}

ksys::act::Actor* Bullet::m31() {
    if (isArrow()) {
        if (auto* parent = sead::DynamicCast<ksys::act::Actor>(getConnectedCalcParent()))
            return parent->m31();
    }
    return DynamicActor::m31();
}

ksys::act::Actor* Bullet::m48() {
    if (mAttackerMaybe.hasProc())
        return sead::DynamicCast<ksys::act::Actor>(mAttackerMaybe.getProc(nullptr, nullptr));
    return DynamicActor::m48();
}

void Bullet::setAttackerMaybe(ksys::act::Actor* attacker) {
    mAttackerMaybe.acquire(attacker, false);
}

void Bullet::setAttackerMaybe(const ksys::act::BaseProcLink& attacker) {
    mAttackerMaybe = attacker;
}

ksys::act::Actor* Bullet::getOwner() {
    if (mOwner.hasProc())
        return sead::DynamicCast<ksys::act::Actor>(mOwner.getProc(nullptr, nullptr));
    return nullptr;
}

void Bullet::setOwner(ksys::act::Actor* owner) {
    mOwner.acquire(owner, false);
}

void Bullet::setOwner(const ksys::act::BaseProcLink& owner) {
    mOwner = owner;
}

void Bullet::setShootParams(const BulletShootParams& params) {
    mShootParams = params;
}

void Bullet::onEnterCalcInit() {
    DynamicActor::onEnterCalcInit();
    mBulletFlags.reset(1 | 2);

    if (const auto* link = getParam()->getRes().mActorLink) {
        if (!link->hasTag(ksys::act::tags::Arrow)) {
            if (getParam()->getRes().mGParamList->getBullet()->mNoHitParent.ref()) {
                auto* physics = getPhysics();
                if (physics && mOwner.hasProc()) {
                    physics->setGroupHandler(
                        getActorGroupHandler(&mOwner, ksys::phys::ContactLayerType::Entity));
                    physics->setGroupHandler(
                        getActorGroupHandler(&mOwner, ksys::phys::ContactLayerType::Sensor));
                }
            }
        } else if (link->hasTag(ksys::act::tags::Arrow)) {
            x_7();
        }
    }

    if (mBulletFlags.isOff(4)) {
        const auto* param = getParam()->getRes().mGParamList->getBullet();
        if (param && param->mIsLimitCount.ref()) {
            ksys::act::ActorLimiter::instance()
                ->get(ksys::act::ActorLimiter::Category::Bullets)
                .addActor(this, true);
            mBulletFlags.set(4);
        }
    }
}

// NON_MATCHING: different registers for the model offset calculation
void Bullet::preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) {
    DynamicActor::preCalcBegin(setter);

    if (isArrow()) {
        if (mAttackerMaybe.hasProc()) {
            auto* attacker = m48();
            if (attacker && ksys::act::isPlayerProfile(attacker)) {
                auto* physics = getPhysics();
                if (setter && physics) {
                    setter->set(0, 1);
                    physics->setUseSystemTimeFactor(false);
                }
            }
        } else if (auto* weapon = sead::DynamicCast<Weapon>(getConnectedCalcParent())) {
            if (auto* holder = weapon->getParentActor()) {
                mAttackerMaybe.acquire(holder, false);
                if (ksys::act::isPlayerProfile(holder)) {
                    setAttackSensorTargetMaskFFFD(getActorAttackSensor(this));
                } else if (ksys::act::isNPCProfile(holder)) {
                    setAttackSensorTargetMask8(getActorAttackSensor(this));
                } else {
                    const bool is_enemy = ksys::act::isEnemyProfile(holder);
                    auto* sensor = getActorAttackSensor(this);
                    if (is_enemy)
                        setAttackSensorTargetMask15(sensor);
                    else
                        setAttackSensorTargetMaskFFFF(sensor);
                }
            }
        }

        auto* bow = sead::DynamicCast<Weapon>(getConnectedCalcParent());
        if (bow) {
            x_57(bow);
            if (bow->getActionRequest().isShotMaybe()) {
                mActorFlags2.setDirect(mActorFlags2.getDirect() & ~0x21);
                if (mModel)
                    mModel->x(true, false);
            }
        }

        if (auto* xlink = mXLink) {
            if (bow && bow->getModel())
                xlink->setFlag4(bow->getModel()->isVisible(0));
            else
                xlink->setFlag4(true);
        }

        if (isBeingShotByPlayer() || mShootParams._4d) {
            bool has_offset = false;
            if (auto* weapon = sead::DynamicCast<Weapon>(getConnectedCalcParent())) {
                mMtx.getTranslation(mModelOffset);
                mModelOffset -= weapon->getAttackPosMaybe();
                has_offset = true;
            } else if (mShootParams._4d) {
                const sead::Vector3f offset = mShootParams._64 - mShootParams.pos;
                mShootParams._4d = false;
                mModelOffset = offset;
                has_offset = true;
            }

            if (has_offset) {
                mModelOffsetSpeed = mModelOffset.length();
                mModelOffsetSpeed /= f32(u8(sead::Mathi::max(sub_7100674774(), 1)));
            }
        }
    }

    mUserLink.applyRequest();
}

inline bool Bullet::isBeingShotByPlayer() {
    auto* weapon = sead::DynamicCast<Weapon>(getConnectedCalcParent());
    return weapon && weapon->isParentPlayer() && weapon->getActionRequest().isShotMaybe();
}

// NON_MATCHING: different scheduling for the matrix multiplication
void Bullet::postSensorCalc() {
    DynamicActor::postSensorCalc();
    mBulletFlags.reset(0x10);

    if (isArrow()) {
        if (!ksys::VFR::chaseVec(&mModelOffset, sead::Vector3f::zero, mModelOffsetSpeed)) {
            sead::Vector3f pos = mMtx.getTranslation();
            pos += mModelOffset;
            sead::Matrix34f mtx;
            mtx.setBase(0, mMtx.getBase(0));
            mtx.setBase(1, mMtx.getBase(1));
            mtx.setBase(2, mMtx.getBase(2));
            mtx.setTranslation(pos);
            mModel->setMatrix(mtx);
            mModel->updateWorldMatrix();
        }
        return;
    }

    if (_bc0.hasProc() && !_bc0.isAccessingSpecifiedProcUnsafe(nullptr)) {
        auto* actor = sead::DynamicCast<ksys::act::Actor>(_bc0.getProc(nullptr, nullptr));
        if (actor && actor->getModel()) {
            sead::Matrix34f mtx = actor->getModel()->getMatrix();
            mtx.setMul(mtx, _cc4);
            mMtx.setTranslation(mtx.getTranslation());
            setMtx(mMtx, true, true);
            nullsub_4648();
        }
        _bc0.reset();
    }
}

bool Bullet::getChemicalPos(sead::Vector3f* pos, ksys::act::Chemical* chemical) {
    if (mBulletFlags.isOff(0x200))
        return DynamicActor::getChemicalPos(pos, chemical);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mOwner, &accessor);
    accessor.getActorMtx().getTranslation(*pos);
    return true;
}

void Bullet::updateMtxFromPhysics() {
    if (mBulletFlags.isOn(1)) {
        auto* body = getMainBody();
        auto* atk_bodies = getRigidBody(getStr_Atk().cstr());
        if (body) {
            if (atk_bodies && hasAttackInfo(this)) {
                auto* info = getAttackInfo(this, 0);
                if (info->flags & 0xb) {
                    body->setPosition(info->pos);
                    const int num = atk_bodies->getRigidBodies().size();
                    for (int i = 0; i < num; ++i)
                        atk_bodies->getRigidBody(i)->setPosition(info->pos);
                    mMtx = body->getTransform();
                    nullsub_4648();
                } else {
                    body->setPosition(info->pos);
                    const int num = atk_bodies->getRigidBodies().size();
                    for (int i = 0; i < num; ++i)
                        atk_bodies->getRigidBody(i)->setPosition(info->pos);
                }
            } else {
                auto* contacts = body->getContactPointInfo();
                if (contacts && contacts->getNumContactPoints() != 0 &&
                    contacts->begin().isValid()) {
                    const sead::Vector3f pos = contacts->begin().getPointPosition(
                        ksys::phys::ContactPointInfo::Iterator::Point::BodyB);
                    body->setPosition(pos);
                    if (atk_bodies) {
                        const int num = atk_bodies->getRigidBodies().size();
                        for (int i = 0; i < num; ++i)
                            atk_bodies->getRigidBody(i)->setPosition(pos);
                    }
                }
            }
        }
    }
    DynamicActor::updateMtxFromPhysics();
}

const ksys::act::BaseProcLink&
Bullet::getOwnerLink(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* bullet = sead::DynamicCast<Bullet>(accessor.getActor());
    if (!bullet)
        return ksys::act::getDummyBaseProcLink();
    return bullet->mOwner;
}

bool Bullet::isFlag2SetMaybe(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* bullet = sead::DynamicCast<Bullet>(accessor.getActor());
    return bullet ? bullet->mBulletFlags.isOn(2) : false;
}

bool Bullet::isDamageScaleEnabled(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* bullet = sead::DynamicCast<Bullet>(accessor.getActor());
    return bullet ? bullet->mBulletFlags.isOn(0x100) : false;
}

f32 Bullet::getDamageScale(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* bullet = sead::DynamicCast<Bullet>(accessor.getActor());
    return bullet ? bullet->mDamageScale : 1.0f;
}

void Bullet::setIsUseAtCollision(const ksys::act::ActorLinkConstDataAccess& accessor, bool on,
                                 ksys::act::BaseProc* user) {
    setMapUnitParam<bool, ksys::AIDefParamType::Bool>(accessor, "IsUseAtCollision", on, user);
}

void Bullet::setAttackPower(const ksys::act::ActorLinkConstDataAccess& accessor, s32 power,
                            ksys::act::BaseProc* user) {
    setMapUnitParam<s32, ksys::AIDefParamType::Int>(accessor, "AttackPower", power, user);
}

void Bullet::setAttackAttr(const ksys::act::ActorLinkConstDataAccess& accessor, s32 attr,
                           ksys::act::BaseProc* user) {
    setMapUnitParam<s32, ksys::AIDefParamType::Int>(accessor, "AttackAttr", attr, user);
}

void Bullet::setAttackType(const ksys::act::ActorLinkConstDataAccess& accessor, s32 type,
                           ksys::act::BaseProc* user) {
    setMapUnitParam<s32, ksys::AIDefParamType::Int>(accessor, "AttackType", type, user);
}

void Bullet::setCutGrassType(const ksys::act::ActorLinkConstDataAccess& accessor, s32 type,
                             ksys::act::BaseProc* user) {
    setMapUnitParam<s32, ksys::AIDefParamType::Int>(accessor, "CutGrassType", type, user);
}

void Bullet::setXLinkKey(const ksys::act::ActorLinkConstDataAccess& accessor,
                         const sead::SafeString& key, ksys::act::BaseProc* user) {
    const sead::SafeString param = "XLinkKey";
    if (auto* bullet = getLinkedBullet(accessor, user))
        bullet->getRootAi()->getMapUnitParams().setString(key, param);
}

void Bullet::setRange(const ksys::act::ActorLinkConstDataAccess& accessor, f32 range,
                      ksys::act::BaseProc* user) {
    setMapUnitParam<f32, ksys::AIDefParamType::Float>(accessor, "Range", range, user);
}

void Bullet::setScaleTime(const ksys::act::ActorLinkConstDataAccess& accessor, f32 time,
                          ksys::act::BaseProc* user) {
    setMapUnitParam<f32, ksys::AIDefParamType::Float>(accessor, "ScaleTime", time, user);
}

void Bullet::setAttackTarget(const ksys::act::ActorLinkConstDataAccess& accessor, s32 target,
                             ksys::act::BaseProc* user) {
    setMapUnitParam<s32, ksys::AIDefParamType::Int>(accessor, "AttackTarget", target, user);
}

void Bullet::setAttackDirType(const ksys::act::ActorLinkConstDataAccess& accessor, s32 type,
                              ksys::act::BaseProc* user) {
    setMapUnitParam<s32, ksys::AIDefParamType::Int>(accessor, "AttackDirType", type, user);
}

void Bullet::setGolemPartInitialIceMagic(const ksys::act::ActorLinkConstDataAccess& accessor,
                                         bool on, ksys::act::BaseProc* user) {
    setAITreeParam<bool, ksys::AIDefParamType::Bool>(accessor, "GolemPartInitialIceMagic", on,
                                                     user);
}

void Bullet::setGolemPartInitialBurn(const ksys::act::ActorLinkConstDataAccess& accessor, bool on,
                                     ksys::act::BaseProc* user) {
    setAITreeParam<bool, ksys::AIDefParamType::Bool>(accessor, "GolemPartInitialBurn", on, user);
}

void Bullet::setTextureArrayIndex(const ksys::act::ActorLinkConstDataAccess& accessor, u32 index,
                                  ksys::act::BaseProc* user) {
    auto* bullet = getLinkedBullet(accessor, user);
    if (!bullet || !bullet->getModel())
        return;

    ksys::gfx::UkingModelRenderOptionsMgr::instance()->setTextureArrayIndex(bullet->getModel(),
                                                                            index);
    bullet->xlinkEventOn(0x19, index, false);
}

Bullet* Bullet::getLinkedBullet(const ksys::act::ActorLinkConstDataAccess& accessor,
                                ksys::act::BaseProc* user) {
    auto* bullet = sead::DynamicCast<Bullet>(accessor.getActor());
    if (bullet && bullet->isSleep() && bullet->mUserLink.link.hasProcById(user))
        return bullet;
    return nullptr;
}

// NON_MATCHING: the return value is loaded before the store
bool Bullet::getMapUnitParam(const ksys::act::ActorLinkConstDataAccess& accessor, f32* value,
                             const sead::SafeString& key, ksys::act::BaseProc* user) {
    auto* bullet = getLinkedBullet(accessor, user);
    if (!bullet)
        return false;

    const f32* ptr = nullptr;
    if (!bullet->getRootAi()->getMapUnitParam(&ptr, key))
        return false;
    *value = *ptr;
    return true;
}

// NON_MATCHING: the return value is loaded before the store
bool Bullet::getMapUnitParam(const ksys::act::ActorLinkConstDataAccess& accessor,
                             sead::Vector3f* value, const sead::SafeString& key,
                             ksys::act::BaseProc* user) {
    auto* bullet = getLinkedBullet(accessor, user);
    if (!bullet)
        return false;

    const sead::Vector3f* ptr = nullptr;
    if (!bullet->getRootAi()->getMapUnitParam(&ptr, key))
        return false;
    value->set(*ptr);
    return true;
}

bool Bullet::isReflectThrownBullet(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* bullet = sead::DynamicCast<Bullet>(accessor.getActor());
    if (!bullet)
        return false;

    bool* value;
    return bullet->getRootAi()->getAITreeVariable(&value, "IsReflectThrownBullet") && *value;
}

void Bullet::setAttackerMaybe(const ksys::act::ActorLinkConstDataAccess& accessor,
                              ksys::act::Actor* attacker, ksys::act::BaseProc* user) {
    if (auto* bullet = getLinkedBullet(accessor, user))
        bullet->mAttackerMaybe.acquire(attacker, false);
}

void Bullet::setOwner(const ksys::act::ActorLinkConstDataAccess& accessor, ksys::act::Actor* owner,
                      ksys::act::BaseProc* user) {
    if (auto* bullet = getLinkedBullet(accessor, user))
        bullet->mOwner.acquire(owner, false);
}

void Bullet::setCF8(const ksys::act::ActorLinkConstDataAccess& accessor, f32 value,
                    ksys::act::BaseProc* user) {
    if (auto* bullet = getLinkedBullet(accessor, user))
        bullet->_cf8 = value;
}

void Bullet::setGravityFactor(const ksys::act::ActorLinkConstDataAccess& accessor, f32 factor,
                              ksys::act::BaseProc* user) {
    if (auto* bullet = getLinkedBullet(accessor, user)) {
        if (auto* body = bullet->getMainBody())
            body->setGravityFactor(factor);
    }
}

bool Bullet::isHoldByOwner(const ksys::act::ActorLinkConstDataAccess& accessor,
                           const ksys::act::ActorLinkConstDataAccess& owner) {
    auto* bullet = sead::DynamicCast<Bullet>(accessor.getActor());
    if (!bullet)
        return false;

    accessor.debugLog(0, "isHoldByOwner");
    return bullet->mBulletFlags.isOn(0x80) && owner.hasProc(bullet->mOwner);
}

bool Bullet::isHold(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* bullet = sead::DynamicCast<Bullet>(accessor.getActor());
    if (!bullet)
        return false;

    accessor.debugLog(0, "isHold");
    return bullet->mBulletFlags.isOn(0x80);
}

bool Bullet::isFittingOrShootingArrow(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* bullet = sead::DynamicCast<Bullet>(accessor.getActor());
    if (!bullet)
        return false;

    accessor.debugLog(0, "isFittingOrShootingArrow");
    auto* chemical = bullet->x_4(0);
    return chemical && chemical->getFlagsC().isOn(0x4000);
}

}  // namespace uking::act
