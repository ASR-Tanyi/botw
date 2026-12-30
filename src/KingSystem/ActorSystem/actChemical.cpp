#include "KingSystem/ActorSystem/actChemical.h"
#include <cmath>
#include "KingSystem/Chemical/chmSystem.h"
#include "KingSystem/World/worldManager.h"

namespace ksys {

// 0x0000007100f3d304
s32 getSceneStatus();

}  // namespace ksys

namespace ksys::chm {

bool ChemicalStateAccum::addElectricity(const act::Chemical* source, bool unused, bool debug) {
    edit();

    if (mState->charge_id == source->mChargeId) {
        if (mElectricityLevel <= source->mElectricityLevel)
            return false;
    } else if (mState->voltage == source->mVoltage) {
        if (mElectricityLevel <= source->mElectricityLevel)
            return false;
    } else if (!(mState->voltage < source->mVoltage)) {
        return false;
    }

    mState->voltage = source->mVoltage;
    mState->charge_id = source->mChargeId;
    mElectricityLevel = source->mElectricityLevel;
    mState->electricity = source->mElectricity;

    if ((source->hasMaterialAttribute(0x4000) && source->_c.isOn(0x40)) ||
        source->isElectrifiable2() || source->isElectrifiable()) {
        mSourceId = source->mId;
    } else if (source->mChargeSourceId != 0) {
        mSourceId = source->mChargeSourceId;
    }

    if (debug)
        System::notifyDebugMaybe(this);
    return true;
}

inline void ChemicalStateAccum::setFire(ElementInstance* fire, s32 level, f32 distance,
                                        bool from_env) {
    auto* state = edit();
    if (state->fire_level3 < level ||
        (state->fire_level3 == level && mFireDistanceMaybe > distance)) {
        state->fire = fire;
        mState->fire_level3 = level;
        mFireLevel = level;
        mFireDistanceMaybe = distance;
        mState->flags.change(0x1000, from_env);
        if (fire && fire->getOwner())
            mState->flags.change(0x2000, fire->getOwner()->getFlagsC().isOn(0x4000000));
    }
}

}  // namespace ksys::chm

namespace ksys::act {

// These are never set.
bool sPrintElectricityMaybe = false;
bool sPrintElectricity2Maybe = false;

inline bool Chemical::canBeAffectedBy(const chm::ElementInstance* element) const {
    if (_8.isOff(2))
        return false;
    if (mHolder && !mHolder->isAddedToWorld())
        return false;
    if (mDisabledAttributesMaybe.isOn(0x20))
        return false;
    if (element && element->getOwner() && element->getOwner()->mDisabledAttributesMaybe.isOn(0x40))
        return false;
    if (_c.isOn(0x40000000))
        return false;
    if (element && element->getOwner() && element->getOwner()->_c.isOn(0x40000000))
        return false;
    if (mHolder && mHolder->m15()) {
        if (!element || !element->getConfig() || element->getType() != chm::ElementType::ShockWave)
            return false;
    }
    return true;
}

Chemical::Chemical() {
    notifyDebugMaybe();
}

Chemical::~Chemical() {
    if (mHolder)
        notifyDebugMaybe();
    finalize();
    mStateAccum.freeBuffer();
}

bool Chemical::finalize() {
    if (_8.isOff(4)) {
        if (mHolder)
            notifyDebugMaybe();
        _8.set(4);
        notifyDebugMaybe();
    } else if (mHolder) {
        notifyDebugMaybe();
    }

    if (mWorld)
        mWorld->removeObject(this);
    return true;
}

void Chemical::allocStateBuffer(sead::Heap* heap) {
    mStateAccum.allocBuffer(heap);
}

void Chemical::removeFromWorld() {
    if (mWorld)
        mWorld->removeObject(this);
}

void Chemical::sub_7100D8EAB4(s32 x) {
    mId = x;
}

void Chemical::init(const chm::IShape* shape, chm::ObjectHolder* holder) {
    notifyDebugMaybe();

    if (!shape->getResTypeId().isEmpty()) {
        // This is what is left of a debug check.
        static_cast<void>(shape->getResTypeId() == "----");
    }

    const auto& material = chm::SystemConfig::instance()->getMaterial(shape->getResTypeId());
    mId = chm::System::instance()->issueId();
    mHolder = holder;
    mMaterial = &material;
    mShape = shape;
    _8.makeAllZero();
    _c.makeAllZero();

    if (hasMaterialAttribute(0x80040))
        _c.set(2);
    else if (shape->getName() == "Player")
        _c.set(2);

    if (mMaterial->id.ref() == "rope")
        _c.set(0x10000000);
    if (mMaterial->id.ref() == "wire")
        _c.set(0x30000000);

    _30 = mHolder->m22();
    mWorld = nullptr;
    mEnvInfo = nullptr;
    mStateAccum.setName(mHolder->getName());

    _b8 = 0;
    _bc.makeAllZero();
    mDisabledAttributesMaybe.makeAllZero();
    mState = Neutral;
    mNextState = Neutral;
    mPrevState = Neutral;
    mStateFrames = 0;
    _c4 = 1.0f;
    mEnvWetRatio = 0.0f;
    resetEnvOverride();
    mAirLevel = 1;
    resetMotion();
    _12c.set(0, 0, 0);
    _138 = 0;
    _13c = 0.0f;
    _140.set(0, 0, 0);
    _14c = 1.0f;
    _150 = 1.0f;
    _154 = 0.0f;
    _158.set(0, 0, 0);
    mMaxAirTemperatureDiff = 0.0f;
    mMinAirTemperatureDiff = 0.0f;
    mEnvTemperature = 23.0f;
    mOuterTemperature = 23.0f;
    mTemperature = 23.0f;
    _178 = 23.0f;
    _17c = 23.0f;
    mFireProofLevel = mMaterial->fire_proof_level.ref();
    _181 = 0;
    mFireLevel = 2;
    mBurnTime = 0.0f;
    mIgnitionCount = 0.0f;
    mWetRatio = 0.0f;
    mWaterMass = 0.0f;
    mIceMass = 0.0f;
    mIceRatio = 0.0f;
    _1a0 = 0.0f;
    mElectricityLevel = 0xff;
    mChargeId = 0;
    _1ac = 0;
    mChargeSourceId = 0;
    mCharge = 0.0f;
    mVoltage = 0.0f;
    mCurrent = 0.0f;
    mLightningId = 0;
    _1c4 = 0.0f;
    _230 = 0.0f;

    sub_7100D8EEE0();
}

void Chemical::sub_7100D8EEE0() {
    notifyDebugMaybe();

    const f32 temperature = mEnvInfo ? mEnvInfo->getTemperature() : 23.0f;
    mState = Neutral;
    mNextState = Neutral;
    mTemperature = temperature;
    _178 = temperature;
    _17c = temperature;
    mFireLevel = 0;
    mBurnTime = 0.0f;
    mIgnitionCount = 0.0f;
    mWetRatio = 0.0f;
    mWaterMass = 0.0f;
    mIceMass = 0.0f;
    mIceRatio = 0.0f;
    _1a0 = 0.0f;
    mElectricityLevel = 0xff;

    if (hasMaterialAttribute(0x800))
        mWetRatio = 1.0f;

    if (hasMaterialAttribute(0x80040)) {
        mNextState = Frozen;
        _17c = 0.0f;
        mTemperature = 0.0f;
        _178 = 0.0f;
        mWetRatio = 1.0f;
        mIceRatio = 1.0f;
        mIceMass = mMaxWaterMass;
        mWaterMass = mMaxWaterMass;
    }

    if (isElectrifiable() || isElectrifiable2())
        mChargeId = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
    if (isElectrifiable2())
        mElectricityLevel = 0;

    updatePhysicalProperties();
    removeFire();
    removeElement(mExplosion0, false);
    removeElement(mExplosion1, false);
    removeElement(mElectricity, true);
    removeElement(_1f0, true);
    removeElement(_1f8, true);
    removeElement(_1f0, true);
    removeElement(_1f8, true);
    removeElement(mIceMagic, true);
}

void Chemical::resetAll() {
    sub_7100D8EEE0();
    resetEnvOverride();
}

bool Chemical::addToWorld(chm::World* world) {
    if (mWorld)
        return mWorld == world;

    _8.set(8);
    mWorld = world;
    if (world->requestAddObject(this))
        return true;

    _8.reset(8);
    mWorld = nullptr;
    return false;
}

void Chemical::requestRemoveFromWorld() {
    if (_8.isOn(2 | 8))
        _8.set(0x10);
}

void Chemical::onWorldChanged(chm::World* world, bool removed) {
    notifyDebugMaybe();

    if (removed) {
        if (world)
            return;
        _8.reset(2 | 8);
    } else {
        auto flags = _8;
        flags.reset(2);
        if (world) {
            flags.reset(8);
            flags.set(2);
            _8 = flags;
            mWorld = world;
            updateAddedState();
            mStateAccum.setName(mHolder->getName());
            updateState(true);
            mHolder->onUpdated();
            return;
        }
        _8 = flags;
    }

    _8.reset(2 | 0x10);
    mWorld = nullptr;
    removeElements();
    mEnvWetRatio = 0.0f;
    resetEnvOverride();
    resetMotion();
    if (mHolder)
        mHolder->onRemovedFromWorld();
}

void Chemical::updateAddedState() {
    mStateAccum.edit();

    auto* holder = mHolder;
    if (!holder)
        return;

    holder->m5();
    _bc.change(0x400, holder->m14());
    if (_bc.isOff(0x400)) {
        _c.reset(1 | 0x10);
        _bc.reset(0x1800);
        _c.change(0x40000000, holder->m19());
    }
}

inline bool Chemical::isElectricSword() const {
    const auto flags = _c;
    return mMaterial && flags.isOff(0x2000000) && mMaterial->id.ref() == "electric_sword";
}

// NON_MATCHING: regalloc; the condition that checks whether the fire was just created is inverted
void Chemical::updateState(bool notify_holder) {
    if (_8.isOn(4) || !mWorld || _bc.isOn(0x400) || getSceneStatus() == 5)
        return;

    if (mEnvInfo) {
        if (_c.isOn(2))
            mEnvInfo->flags.set(2);
        else
            mEnvInfo->flags.reset(2);
    }

    if (hasMaterialAttribute(0x80040)) {
        mState = Frozen;
        mNextState = Frozen;
        mPrevState = Frozen;
        if (notify_holder && mHolder)
            mHolder->onStateUpdated(this);
        return;
    }

    if (hasMaterialAttribute(0x8000))
        mNextState = IceMagic;

    if (mWarmAir) {
        if (_bf.isOff(4))
            removeElement(mWarmAir, true);
    } else if (_bf.isOn(4)) {
        chm::ElementCreateArg arg;
        arg.name = "air_warm";
        arg.owner = this;
        arg._28 = 2;
        mWarmAir = mWorld->createElement(arg);
        if (mWarmAir)
            mWarmAir->setAirLevel(mAirLevel);
    }

    if (mCoolAir) {
        if (_bf.isOff(8))
            removeElement(mCoolAir, true);
    } else if (_bf.isOn(8)) {
        chm::ElementCreateArg arg;
        arg.name = "air_cool";
        arg.owner = this;
        arg._28 = 2;
        mCoolAir = mWorld->createElement(arg);
        if (mCoolAir)
            mCoolAir->setAirLevel(mAirLevel);
    }

    if (isElectrifiable2() && !(_bf.isOn(1) && isElectricSword() && mHolder && mHolder->m33())) {
        mElectricityLevel = 0;
        mChargeId = static_cast<u32>(reinterpret_cast<uintptr_t>(this));
        const f32 voltage =
            _bf.isOn(1) ? 0.0f : std::pow(10.0f, mMaterial->electromotive_force.ref());
        const f32 current = voltage / mResistance;
        const f32 charge = voltage * mCapacitance;
        mVoltage = voltage;
        mCharge = charge;
        mCurrent = current;

        if (mElectricity) {
            if (voltage == 0.0f) {
                removeElement(mElectricity, true);
                removeElement(_1f0, true);
                removeElement(_1f8, true);
                mChargeSourceId = 0;
            }
        } else if (voltage > 0.0f) {
            chm::ElementCreateArg arg;
            arg.name = mMaterial->electricity_res_element_name.ref();
            arg.owner = this;
            mElectricity = mWorld->createElement(arg);
            if (mElectricity)
                mElectricity->setElectricCharge(1.0f);
        }
    }

    mPrevState = mState;
    if (mState == mNextState) {
        if (mStateFrames != 0xff)
            ++mStateFrames;
    } else {
        _c.set(1);
        mState = mNextState;
        mStateFrames = 0;
    }

    switch (mState) {
    case Neutral: {
        if (_c.isOn(1)) {
            notifyDebugMaybe();
            removeFire();
            removeElement(mExplosion0, false);
            removeElement(mExplosion1, false);
            if (hasMaterialAttribute(0x10000) && _c.isOn(0x50000))
                mIgnitionCount = 0.0f;
        }

        if (_c.isOn(0x20000000))
            break;

        const auto flags = mStateAccum.getState()->flags;
        const bool from_env = flags.isOn(0x1000);
        const bool from_unk = flags.isOn(0x2000);
        s32 fire_level = mStateAccum.getFireLevel();
        bool should_ignite = false;

        if (!hasMaterialAttribute(0x10000)) {
            bool is_hot = false;
            if (isIgnitable() && mMaterial->ignition_point.ref() <= mTemperature)
                is_hot = true;
            if (isIgnitable() && isOnFire() && mMaterial->ignition_point.ref() <= _178)
                is_hot = true;
            should_ignite |= is_hot;
            if (fire_level == 0 && should_ignite)
                fire_level = 1;
        }

        if (isIgnitable() && isOnFire() && hasMaterialAttribute(0x200) && mWetRatio == 0.0f)
            should_ignite = true;
        if (isIgnitable() && hasMaterialAttribute(0x4001000))
            should_ignite |= flags.isOn(8);

        if (hasMaterialAttributes(0x10001) && mDisabledAttributesMaybe.isOff(1)) {
            const bool reached = mIgnitionCount >= mWorld->getCharacterIgnitionCount();
            if (mStateAccum.getMaxTemperature() > 5000.0f) {
                should_ignite = true;
                fire_level = 2;
            } else {
                should_ignite |= reached;
            }
        }

        if (hasMaterialAttribute(1) && !hasMaterialAttribute(0x10000) &&
            mDisabledAttributesMaybe.isOff(1)) {
            if (mIgnitionCount >= mWorld->getObjectIgnitionCount())
                should_ignite = true;
        }

        if (isIgnitable() && mStateAccum.getState()->flags.isOn(0x400) &&
            !hasMaterialAttribute(0x10000)) {
            fire_level = sead::Mathi::max(fire_level, 1);
            should_ignite = true;
        }

        if (should_ignite && !(isConductiveMaybe() && hasMaterialAttribute(0x4000) &&
                               !hasMaterialAttribute(0x10000))) {
            if (!(mWetRatio > 0.75f) && !(mEnvWetRatio > 0.0f) &&
                !(mEnvOverrideRatio > 0.2f && mEnvOverrideType != 2)) {
                ignite(_b8 & 2, fire_level, from_env, false, from_unk);
            }
        }

        if (mIceRatio > 0.2f)
            mNextState = Frozen;
        break;
    }

    case Frozen:
        if (_c.isOn(1)) {
            notifyDebugMaybe();
            removeFire();
            removeElement(mExplosion0, false);
            removeElement(mExplosion1, false);
        }
        mIgnitionCount = 0.0f;
        if (!hasMaterialAttribute(0x80040))
            mIceRatio = 1.0f;
        break;

    case Burn:
        if (_c.isOn(1))
            notifyDebugMaybe();

        if (isIgnitable()) {
            bool created = false;
            if (!mFire) {
                notifyDebugMaybe();
                chm::ElementCreateArg arg;
                arg.name = mMaterial->burn_res_element_name.ref();
                arg.owner = this;
                mFire = mWorld->createElement(arg);
                if (mFire && hasMaterialAttribute(0x200)) {
                    mTemperature = _178 = mFire->getTemperature();
                }
                created = true;
            }
            if (!mFireWarmAir) {
                chm::ElementCreateArg arg;
                arg.name = mMaterial->warm_res_element_name.ref();
                arg.owner = this;
                arg._28 = 2;
                mFireWarmAir = mWorld->createElement(arg);
                if (mFireWarmAir)
                    mFireWarmAir->setAirLevel(mFire ? mFire->getFireLevel() : 2);
            }
            if (created)
                break;
        }

        if (_b8 & 2)
            _c.set(0x100000);

        if (hasMaterialAttribute(0x200000) && !(mState == Burn && _c.isOn(0x100000))) {
            sub_7100D90B78();
            mNextState = BFFailure;
            break;
        }

        mIgnitionCount = getMaxIgnitionCount();

        if (!hasMaterialAttribute(0x2000000)) {
            if (mWetRatio > 0.75f || (mEnvOverrideRatio > 0.3f && mEnvOverrideType != 2) ||
                (mEnvWetRatio > 0.09f &&
                 !(mState == Burn && _c.isOn(0x100000) && hasMaterialAttribute(0x200000)))) {
                mNextState = Neutral;
                if (mTemperature > mMaterial->ignition_point.ref())
                    mTemperature = 100.0f;
                _bc.set(0x800);
            } else if (!(mEnvWetRatio > 0.09f)) {
                if (getBurnRatioMaybe() <= 0.0f) {
                    mNextState = Neutral;
                } else if (mBurnTime <= 0.0f && !mHolder->m15()) {
                    mNextState = hasMaterialAttribute(0x10) ? Explosion : BurnOut;
                    break;
                }
            }
        }

        if (mNextState == Neutral)
            mIgnitionCount -= 1.0f;
        break;

    case BurnOut:
        if (_c.isOn(1))
            notifyDebugMaybe();
        mIgnitionCount = 0.0f;
        break;

    case Explosion:
        if (_c.isOn(1)) {
            notifyDebugMaybe();

            {
                chm::ElementCreateArg arg;
                arg.name = mMaterial->exp_res_element_name.ref();
                arg._28 = 1;
                arg.owner = this;
                arg.position = mHolder->getPosition();
                mExplosion0 = mWorld->createElement(arg);
                if (mExplosion0 && mExplosion0->getType() == chm::ElementType::Fire)
                    _c.set(0x8000000);
            }
            {
                chm::ElementCreateArg arg;
                arg.name = mMaterial->exp_res_element_name1.ref();
                arg._28 = 1;
                arg.owner = this;
                arg.position = mHolder->getPosition();
                mExplosion1 = mWorld->createElement(arg);
                if (mExplosion1 && mExplosion1->getType() == chm::ElementType::Fire)
                    _c.set(0x8000000);
            }
            removeElement(mExplosion0, false);
            removeElement(mExplosion1, false);
        }
        mIgnitionCount = getMaxIgnitionCount();
        break;

    case Destroy:
        mIgnitionCount = 0.0f;
        break;

    case IceMagic:
        if (_c.isOn(1))
            notifyDebugMaybe();
        mIgnitionCount = 0.0f;
        if (mIceMagic) {
            if (_bf.isOn(2))
                removeElement(mIceMagic, true);
        } else if (_bf.isOff(2)) {
            chm::ElementCreateArg arg;
            arg.name = mMaterial->ice_magic_res_element_name.ref();
            arg.owner = this;
            mIceMagic = mWorld->createElement(arg);
        }
        break;

    case BFFailure:
        mIgnitionCount = 0.0f;
        if (_b8 & 2)
            sub_7100D8EEE0();
        if (mStateFrames == 0xff)
            sub_7100D8EEE0();
        break;
    }

    if (mState != Burn && mNextState != Burn)
        _c.reset(0x100000);

    if (notify_holder && mHolder)
        mHolder->onStateUpdated(this);
}

void Chemical::removeElements() {
    notifyDebugMaybe();
    removeFire();
    removeElement(mExplosion0, false);
    removeElement(mExplosion1, false);
    removeElement(mElectricity, true);
    removeElement(_1f0, true);
    removeElement(_1f8, true);
    removeElement(_1f0, true);
    removeElement(_1f8, true);
    removeElement(mIceMagic, true);
    removeElement(mLightningShockWave, false);
    removeElement(mLightningFire, false);
    removeElement(mWarmAir, true);
    removeElement(mCoolAir, true);
}

void Chemical::updatePhysicalProperties() {
    const f32 volume = mHolder->getVolume();
    mVolume = volume;

    if (hasMaterialAttribute(0x80040)) {
        mWetRatio = 1.0f;
        mIceRatio = 1.0f;
        const f32 mass = mHolder->getMass();
        mMaxWaterMass = mass;
        mIceMass = mass;
        mWaterMass = mass;
        const f32 ice_volume = mHolder->getVolume();
        mVolume = ice_volume;
        mOccupiedVolume = ice_volume;
    } else if (hasMaterialAttribute(0x800)) {
        mOccupiedVolume = volume;
        mWaterMass = volume * 1000.0f;
        mMaxWaterMass = volume * 1000.0f;
    } else {
        mOccupiedVolume = volume * mShape->getVolumeOccupancy();
    }

    // The object is assumed to be a sphere.
    const f32 cFourPi = 4.0f * sead::Mathf::pi();
    mSurfaceArea = std::pow(mVolume * 3.0f / cFourPi, 2.0f / 3.0f) * cFourPi;
    mCrossSectionArea = mSurfaceArea * 0.25f;
    mRadius = sead::Mathf::sqrt(mCrossSectionArea / sead::Mathf::pi());

    mHeatCapacity = mMaterial->heat_capacity.ref() * mHolder->getMass() * 1000.0f;
    mSurfaceHeatCapacity =
        sead::Mathf::clampMax(mHeatCapacity * mSurfaceArea * 0.05f / mVolume, mHeatCapacity);

    if (!hasMaterialAttribute(0x80040 | 0x800)) {
        mMaxWaterMass =
            mSurfaceArea * (hasMaterialAttribute(4) ? mMaterial->wetting_amount.ref() : 0.1f);
    }

    mBurnTime = _c.isOn(0x100) ? mBurnTimeOverride : mHolder->getMass() / mSurfaceArea;

    if (isConductiveMaybe() && mVolume > 0.0f) {
        mResistance = std::pow(10.0f, mMaterial->electrical_resistivity.ref()) *
                      (mRadius / mCrossSectionArea);
        constexpr f32 cVacuumPermittivity = 8.854e-12f;
        if (!hasMaterialAttribute(0x80)) {
            mCapacitance = mRadius * cFourPi * cVacuumPermittivity;
        } else if ((mCapacitance = std::pow(10.0f, mMaterial->electrical_capacitance.ref())) <=
                   0.0f) {
            mCapacitance = 1.0f;
        }
        mVoltage = mCharge / mCapacitance;
    }
}

void Chemical::removeFire() {
    notifyDebugMaybe();
    removeElement(mFire, true);
    removeElement(mFireWarmAir, true);
    if (mHolder)
        mHolder->onFireRemoved();
    _c.reset(0x100000);
}

void Chemical::ignite(bool a1, s32 fire_level, bool a3, bool update_state, bool a5) {
    notifyDebugMaybe();
    if (fire_level < 1 || !isIgnitable())
        return;

    mNextState = Burn;
    mFireLevel = fire_level;
    _c.change(0x200000, a3);
    _c.change(0x400000, a5);
    mTemperature = mMaterial->ignition_point.ref();
    _17c = mEnvInfo->getTemperature();
    mWetRatio = 0.0f;
    if (a1)
        _c.set(0x100000);
    if (update_state)
        updateState(false);
}

void Chemical::explode() {
    notifyDebugMaybe();
    if (!hasMaterialAttribute(0x10))
        return;

    _c.set(4);
    mNextState = Explosion;
    const f32 temperature = mMaterial->ignition_point.ref();
    _17c = temperature;
    _178 = temperature;
    mTemperature = temperature;
    mBurnTime = 0.0f;
}

inline void Chemical::burnOut() {
    notifyDebugMaybe();
    if (isIgnitable() && hasMaterialAttribute(2)) {
        mBurnTime = 0.0f;
        mNextState = BurnOut;
    }
}

void Chemical::freeze() {
    notifyDebugMaybe();
    if (mDisabledAttributesMaybe.isOn(2) || hasMaterialAttribute(0x400000))
        return;

    mNextState = Frozen;
    mTemperature = _17c = _178 = sead::Mathf::clampMax(mTemperature, 0.0f);
    mWetRatio = 1.0f;
    mIceRatio = 1.0f;
    mIceMass = mMaxWaterMass;
    mWaterMass = mMaxWaterMass;
}

void Chemical::setPowerEnabledMaybe(bool enabled) {
    _bf.change(1, !enabled);
    updateState(false);
}

bool Chemical::isAnimal() const {
    return mMaterial && mMaterial->id.ref().startsWith("Animal_");
}

void Chemical::sub_7100D90B78() {
    notifyDebugMaybe();
    if (mState != Burn && mNextState != Burn)
        return;

    mNextState = Neutral;
    removeFire();
    mTemperature = (mMaterial->ignition_point.ref() + mOuterTemperature) * 0.5f;
    _178 = mOuterTemperature;
    _17c = mOuterTemperature;
    mIgnitionCount = 0.0f;
}

void Chemical::setIgniteDisabledMaybe(bool disabled) {
    notifyDebugMaybe();
    if (disabled) {
        mDisabledAttributesMaybe.set(1);
        if (mState == Burn || mNextState == Burn)
            mNextState = Neutral;
    } else {
        mDisabledAttributesMaybe.reset(1);
    }
}

void Chemical::setFreezeDisabledMaybe(bool disabled) {
    notifyDebugMaybe();
    if (disabled) {
        mDisabledAttributesMaybe.set(2);
        if (mState == Frozen)
            mNextState = Neutral;
    } else {
        mDisabledAttributesMaybe.reset(2);
    }
}

void Chemical::setElectricityDisabledMaybe(bool disabled) {
    notifyDebugMaybe();
    if (disabled) {
        mDisabledAttributesMaybe.set(4);
        if (mCharge != 0.0f)
            mCharge = 0.0f;
        if (mCurrent != 0.0f)
            mCurrent = 0.0f;
        if (mVoltage != 0.0f)
            mVoltage = 0.0f;
    } else {
        mDisabledAttributesMaybe.reset(4);
    }
}

void Chemical::sub_7100D90E40(bool on) {
    notifyDebugMaybe();
    mDisabledAttributesMaybe.change(0x10, on);
}

void Chemical::sub_7100D90ED0(bool on) {
    notifyDebugMaybe();
    mDisabledAttributesMaybe.change(8, on);
}

void Chemical::sub_7100D90F60(bool on) {
    notifyDebugMaybe();
    mDisabledAttributesMaybe.change(0x20, on);
}

void Chemical::sub_7100D90FF0(bool on) {
    notifyDebugMaybe();
    mDisabledAttributesMaybe.change(0x40, on);
}

bool Chemical::sub_7100D91080() const {
    return mDisabledAttributesMaybe.isOn(0x20);
}

bool Chemical::sub_7100D9108C() const {
    return mDisabledAttributesMaybe.isOn(0x40);
}

void Chemical::sub_7100D91098(bool on) {
    const bool changed = _c.isOn(0x40) != on;
    if (changed)
        notifyDebugMaybe();

    _c.change(0x40, on);
    if (mHolder)
        mHolder->onOffensiveChanged(changed);
}

void Chemical::sub_7100D91158(bool on) {
    if (_c.isOn(0x80) != on)
        notifyDebugMaybe();
    if (_c.isOn(0x80) != on)
        _c.change(0x80, on);
}

f32 Chemical::getIgnitionProgress() const {
    f32 progress;
    if (hasMaterialAttribute(0x10000)) {
        progress = mIgnitionCount / mWorld->getCharacterIgnitionCount();
    } else {
        if (!isIgnitable())
            return 0.0f;
        f32 temperature = mTemperature;
        if (isOnFire())
            temperature = _178;
        progress = temperature / mMaterial->ignition_point.ref();
        if (mIgnitionCount > 0.0f) {
            progress =
                sead::Mathf::max(progress, mIgnitionCount / mWorld->getObjectIgnitionCount());
        }
    }
    return sead::Mathf::clamp(progress, 0.0f, 1.0f);
}

f32 Chemical::getBurnRatioMaybe() const {
    const f32 dryness = sead::Mathf::clamp(1.0f - mEnvWetRatio, 0.0f, 1.0f);
    if (hasMaterialAttribute(0x10200))
        return 1.0f;

    if (!mFire)
        return 0.0f;

    const f32 ignition_point = mMaterial->ignition_point.ref();
    if (ignition_point > _17c) {
        const f32 ratio = mHeatCapacity * (mTemperature - _17c) /
                          ((ignition_point - _17c) * mSurfaceHeatCapacity);
        return dryness * sead::Mathf::clamp(ratio, 0.01f, 1.0f);
    }
    return dryness;
}

s32 Chemical::getFireLevel() const {
    if (mFire)
        return mFire->getFireLevel();
    if (mState == Burn)
        return mFireLevel;
    return 0;
}

void Chemical::setBurnTime(f32 time) {
    _c.set(0x100);
    mBurnTimeOverride = time;
    mBurnTime = time;
}

bool Chemical::sub_7100D913A8() const {
    return !hasMaterialAttribute(0x2000);
}

bool Chemical::isElectrifiableBy(const Chemical* other) const {
    if (mWorld->isDebugTargetMaybe(other))
        chm::System::notifyDebugMaybe(this);

    if (mChargeId == 0xffffffff)
        return mHolder->m27(other);

    const bool result = !hasMaterialAttribute(0x800000);
    if (hasMaterialAttribute(0x4000) && _c.isOn(0x5800))
        return _c.isOn(0x40);
    if (other->hasMaterialAttribute(0x10000) || other->_c.isOn(0x7800))
        return result;
    if (other->isElectrifiable2() && other->_c.isOn(0x40))
        return false;
    return true;
}

s32 Chemical::sub_7100D914C0() const {
    const s32 env_level = mEnvInfo ? mEnvInfo->fire_level : 0;
    const s32 world_level = mWorld ? mWorld->getFireLevelMaybe() : 0;
    return sead::Mathi::max(env_level, world_level);
}

bool Chemical::sub_7100D91508() const {
    if (_c.isOn(0x1000000))
        return false;
    return mWetRatio > 0.0f || mEnvWetRatio > 0.0f;
}

void Chemical::getMtx(sead::Matrix34f* mtx) const {
    if (mHolder)
        mHolder->getMtx(mtx, this);
}

sead::Vector3f Chemical::getPositionMaybe() const {
    return getPosition();
}

bool Chemical::isLightningTargetMaybe() const {
    if (mDisabledAttributesMaybe.isOn(8))
        return true;
    if (!isConductiveMaybe() || hasMaterialAttribute(0x20000))
        return false;
    if (_c.isOn(0x200) || hasMaterialAttribute(0x800))
        return false;
    return mMaterial->electrical_resistivity.ref() < 1.0f;
}

void Chemical::copyState(const Chemical& other) {
    _30 = other._30;
    _c = other._c;
    _b8 = other._b8;
    _bc = other._bc;
    mDisabledAttributesMaybe = other.mDisabledAttributesMaybe;
    _bf = other._bf;
    mState = other.mState;
    mNextState = other.mNextState;
    mPrevState = other.mPrevState;
    mStateFrames = other.mStateFrames;
    _c4 = other._c4;
    _c8 = other._c8;
    _cc = other._cc;
    mEnvOverrideRatio = other.mEnvOverrideRatio;
    mEnvOverrideType = other.mEnvOverrideType;
    mAirLevel = other.mAirLevel;
    _d8 = other._d8;
    _e4 = other._e4;
    _f0 = other._f0;
    _fc = other._fc;
    _108 = other._108;
    _114 = other._114;
    _120 = other._120;
    _138 = other._138;
    _12c = other._12c;
    _13c = other._13c;
    _140 = other._140;
    _14c = other._14c;
    _150 = other._150;
    _154 = other._154;
    _158 = other._158;
    mMaxAirTemperatureDiff = other.mMaxAirTemperatureDiff;
    mMinAirTemperatureDiff = other.mMinAirTemperatureDiff;
    mEnvTemperature = other.mEnvTemperature;
    mOuterTemperature = other.mOuterTemperature;
    mTemperature = other.mTemperature;
    _178 = other._178;
    _17c = other._17c;
    mFireProofLevel = other.mFireProofLevel;
    _181 = other._181;
    mFireLevel = other.mFireLevel;
    mBurnTime = other.mBurnTime;
    mIgnitionCount = other.mIgnitionCount;
    mEnvWetRatio = other.mEnvWetRatio;
    mWetRatio = other.mWetRatio;
    mWaterMass = other.mWaterMass;
    mIceMass = other.mIceMass;
    mIceRatio = other.mIceRatio;
    _1a0 = other._1a0;
    mElectricityLevel = other.mElectricityLevel;
    mChargeId = other.mChargeId;
    _1ac = other._1ac;
    mChargeSourceId = other.mChargeSourceId;
    mCharge = other.mCharge;
    mVoltage = other.mVoltage;
    mCurrent = other.mCurrent;
    mLightningId = other.mLightningId;
    _1c4 = other._1c4;
    mStateAccum.mSourceId = other.mStateAccum.mSourceId;
    mStateAccum.mFireLevel = other.mStateAccum.mFireLevel;
}

bool Chemical::sub_7100D91898() const {
    if (mStateFrames < 30)
        return false;
    if (isIgnitable() && isOnFire())
        return false;
    if (mVoltage > 0.0f)
        return false;
    if (mElectricity)
        return false;
    if (mState != Neutral) {
        const bool burns_out = hasMaterialAttribute(2);
        if (mState != Burn || burns_out)
            return false;
    }
    if (mHolder && !mHolder->m34())
        return false;
    return true;
}

f32 Chemical::getTemperatureMaybe() const {
    return hasMaterialAttribute(0x10000) ? mOuterTemperature : mTemperature;
}

void Chemical::setVoltage(f32 voltage) {
    notifyDebugMaybe();
    if (!isConductiveMaybe())
        return;

    mVoltage = voltage;
    mCharge = mCapacitance * voltage;
}

f32 Chemical::calcEnvTemperature(s32 air_type, s32 air_level) const {
    f32 temperature = mEnvInfo ? mEnvInfo->getTemperature() : 18.0f;
    f32 max_diff = mMaxAirTemperatureDiff;
    f32 min_diff = mMinAirTemperatureDiff;

    if (air_level > 0) {
        switch (air_type) {
        case 1:
        case 2: {
            f32 target = 39.0f;
            if (air_level == 1 && temperature < 0.0f) {
                const f32 t = sead::Mathf::clamp((-10.0f - temperature) * -0.1f, 0.0f, 1.0f);
                target = (1.0f - t) * -40.0f + 39.0f;
            }
            const f32 diff = target - temperature;
            if (diff > 0.0f)
                max_diff = sead::Mathf::max(max_diff, diff);
            break;
        }
        case 3: {
            f32 target = 1.0f;
            if (air_level == 1 && temperature > 40.0f) {
                const f32 t = sead::Mathf::clamp((50.0f - temperature) * 0.1f, 0.0f, 1.0f);
                target = (1.0f - t) * 40.0f + 1.0f;
            }
            const f32 diff = target - temperature;
            if (diff < 0.0f)
                min_diff = sead::Mathf::min(min_diff, diff);
            break;
        }
        default:
            return 0.0f;
        }
    }

    if (sub_7100D914C0() > 0) {
        temperature = 39.0f;
        max_diff = 0.0f;
        min_diff = 0.0f;
    }
    return temperature + (max_diff + min_diff);
}

f32 Chemical::calcTemperature(s32 air_type, s32 air_level) const {
    const f32 env_temperature = calcEnvTemperature(air_type, air_level);
    f32 temperature = env_temperature;
    if (_c.isOff(0x1000000) && mWetRatio > 0.0f)
        temperature = sead::Mathf::clampMax(env_temperature, 18.0f);
    if (sub_7100D914C0() > 0)
        temperature = 39.0f;

    if (mEnvOverrideRatio > 0.0f) {
        f32 target;
        if (mEnvOverrideType == 1)
            target = 39.0f;
        else if (mEnvOverrideType == 2)
            target = 2000.0f;
        else
            target = std::fmin(env_temperature, 18.0f);
        const f32 t = sead::Mathf::clamp(mEnvOverrideRatio * 2.0f, 0.0f, 1.0f);
        temperature += (target - temperature) * t;
    }
    return temperature;
}

KSYS_ALWAYS_INLINE inline void Chemical::addIceMeltRatioForFire(s32 level) {
    switch (level) {
    case 0:
        break;
    case 1:
        mStateAccum.addIceMeltRatio(mWorld->getIceMeltRatioWarmAir());
        break;
    case 2:
        mStateAccum.addIceMeltRatio(mWorld->getIceMeltRatioFire());
        break;
    default:
        mStateAccum.addIceMeltRatio(mWorld->getIceMeltRatioFire2());
        break;
    }
}

// NON_MATCHING: the blocks are ordered differently when there is no element
void Chemical::applyFire(chm::ElementInstance* element, f32 count, bool force, s32 level,
                         bool from_env) {
    notifyDebugMaybe();
    if (!canBeAffectedBy(element))
        return;

    const bool ignition_disabled = _bc.isOn(0x400) || mWorld->getFlags().isOn(0x180000);
    auto* owner = element ? element->getOwner() : nullptr;

    if (from_env) {
        if (mEnvOverrideRatio > (mState == Burn ? 0.3f : 0.2f))
            return;
        if (hasMaterialAttribute(0x200000))
            return;
    }

    if (!force && hasMaterialAttribute(0x10000)) {
        const auto flags = _c;
        if (element && flags.isOn(0x8000) && element->getElement()) {
            const f32 distance = element->getElement()->getDistanceMaybe(this);
            if (distance < mWorld->getPlayerFireMargin())
                return;
        }
    }

    const bool is_own_fire = element == mFire;
    if (owner && !is_own_fire && owner->hasMaterialAttribute(0x2000))
        return;

    if (owner) {
        if (owner->_c.isOn(0x800) && owner->_c.isOff(0x40) && owner->_c.isOn(0x50000))
            return;
        if (owner->_c.isOn(0x800) && _c.isOn(0x800))
            return;
    }

    if (element)
        level = element->getFireLevel();

    if (mStateAccum.setFireLevel(level, from_env))
        mStateAccum.setFlags(0x10);
    if (!from_env)
        mStateAccum.setFlags(0x20);

    const bool different_level = mFireProofLevel != 2 || level != 2;
    if (mFireProofLevel >= level && (from_env || different_level))
        return;

    if (!from_env)
        mStateAccum.setFlags(0x40);

    f32 rate = level == 0 ? 0.0f : level == 1 ? 0.5f : 1.0f;
    if (sub_7100D91508())
        rate = 0.0f;

    if (!element) {
        mStateAccum.setFlags(4);
        mStateAccum.setFlags(1);
        if (hasMaterialAttribute(1) && !(mDisabledAttributesMaybe.isOn(1) || ignition_disabled))
            mStateAccum.addIgnitionCount(rate * count);
        mStateAccum.setFire(nullptr, level, 1.0f, from_env);
        addIceMeltRatioForFire(level);
        return;
    }

    f32 temperature_rate = 1.0f;
    const f32 temperature = mTemperature;
    const f32 fire_temperature =
        element->getElement()->getTemperature(&temperature_rate, getPosition(), this);
    if (temperature_rate <= 0.0f)
        return;

    if (element != mFire) {
        mStateAccum.setFlags(4);
        if (owner) {
            if (owner->_c.isOn(0x40))
                mStateAccum.setFlags(0x4000);
            if (owner->mState == Burn && owner->_c.isOn(0x100000)) {
                const bool unused_electricity = _c.isOn(0x4800) && !isConductiveMaybe();
                if (unused_electricity || hasMaterialAttribute(0x200000)) {
                    notifyDebugMaybe();
                    mStateAccum.setFlags(2);
                }
            }
        }
    }

    if (owner && owner->_c.isOn(0x40))
        mStateAccum.setFlags(8);

    if (hasMaterialAttribute(1) && !(mDisabledAttributesMaybe.isOn(1) || ignition_disabled))
        mStateAccum.addIgnitionCount(rate * count);

    f32 heat_rate = 1.0f - mEnvWetRatio;
    if (element != mFire)
        heat_rate *= element->getElement()->m16(this);

    f32 distance = 0.0f;
    if (element->getElement()->m10())
        distance = element->getElement()->m19(this);

    if (fire_temperature > temperature) {
        const f32 time = count / 30.0f;
        const f32 diff = sead::Mathf::clampMin(fire_temperature - temperature, 0.0f);
        f32 heat = diff * distance * 300.0f;
        heat = time * (heat * mWorld->getFireHeatTransferSpeedRate());
        heat *= mWorld->getHeatTransferSpeedRate();
        mStateAccum.addHeat(heat_rate * heat);
    }
    mStateAccum.addTemperature(fire_temperature);

    mStateAccum.setFire(element, level, distance, from_env);
    addIceMeltRatioForFire(level);
    mStateAccum.setFlags(1);
}

inline f32 Chemical::calcAirTemperature(chm::ElementInstance* element, const sead::Vector3f& pos,
                                        const chm::EnvInfo* env_info) const {
    if (!element->getElement())
        return element->getTemperature();

    f32 rate = 1.0f;
    const f32 temperature = element->getElement()->getTemperature(&rate, pos, this);
    rate = sead::Mathf::clamp(rate, 0.0f, 1.0f);
    if (!env_info)
        return temperature;

    const f32 env_temperature = env_info->getTemperature();
    const f32 new_temperature =
        env_temperature + std::pow(rate, 0.5f) * (temperature - env_temperature);
    if (temperature > 20.0f)
        return sead::Mathf::max(env_temperature, new_temperature);
    return sead::Mathf::min(env_temperature, new_temperature);
}

// NON_MATCHING: regalloc
void Chemical::applyAir(chm::ElementInstance* element, f32 count) {
    notifyDebugMaybe();
    if (!canBeAffectedBy(element))
        return;

    sead::Vector3f direction;
    const f32 speed = element->getElement()->getWind(&direction, getPosition(), this);

    if (element->getElement()->m18())
        mStateAccum.setFlags(0x100000);

    if (element->getFlags().isOn(0x100)) {
        if (speed > 0.0f)
            mStateAccum.add48(direction * speed);
        return;
    }

    if (hasMaterialAttribute(0x1000000) && mState == Burn)
        direction.y = 0.0f;

    if (speed > 0.0f)
        mStateAccum.addWind(direction * speed);

    const f32 temperature = mTemperature;
    const f32 time = count / 30.0f;
    f32 air_temperature = calcAirTemperature(element, getPosition(), mEnvInfo);

    const f32 area = mCrossSectionArea;
    const f32 area_diff = (air_temperature - temperature) * area;
    const f32 speed_rate =
        sead::Mathf::clamp(sead::Mathf::clampMin(speed, 0.0f) / 10.0f, 0.0f, 1.0f);
    const f32 heat = time * (area_diff * (speed_rate * 30.0f + 2.0f));
    mStateAccum.addHeat(mWorld->getHeatTransferSpeedRate() * heat);
    mStateAccum.addTemperature(air_temperature);

    if (_c.isOn(0x8000) && element->getOwner() && element->getOwner()->_c.isOnAll(0x8800)) {
        const auto* owner = element->getOwner();
        u8 type = 0;
        u8 level = 0;
        if (owner->_bf.isOn(4)) {
            type = 2;
            level = owner->mAirLevel;
        } else if (owner->_bf.isOn(8)) {
            type = 3;
            level = owner->mAirLevel;
        } else if (owner->mState == Burn) {
            type = 1;
            level = owner->getFireLevel();
        }
        mStateAccum.setAir(type, level);
    } else {
        const u8 level = element->getAirLevel();
        if (air_temperature < 20.0f) {
            if (level <= 1 && mEnvInfo->getTemperature() > 40.0f) {
                const f32 rate =
                    1.0f -
                    sead::Mathf::clamp((50.0f - mEnvInfo->getTemperature()) * 0.1f, 0.0f, 1.0f);
                air_temperature += (41.0f - air_temperature) * rate;
            }
        } else {
            if (level <= 1 && mEnvInfo->getTemperature() < 0.0f) {
                const f32 rate =
                    1.0f -
                    sead::Mathf::clamp((-10.0f - mEnvInfo->getTemperature()) * -0.1f, 0.0f, 1.0f);
                air_temperature += (-1.0f - air_temperature) * rate;
            }
        }

        const f32 diff = air_temperature - mEnvInfo->getTemperature();
        auto* state = mStateAccum.edit();
        if (diff > 0.0f)
            state->max_temperature_diff = sead::Mathf::max(state->max_temperature_diff, diff);
        else
            state->min_temperature_diff = sead::Mathf::min(state->min_temperature_diff, diff);
    }

    if (mEnvInfo && mEnvInfo->flags.isOn(0x40))
        return;

    if (element->get78() == 2 && element->getTemperature() > 20.0f)
        mStateAccum.addIceMeltRatio(mWorld->getIceMeltRatioWarmAir());
}

// NON_MATCHING: one instruction is scheduled differently
void Chemical::applyWater(chm::ElementInstance* element, f32 count, f32 depth_maybe,
                          const sead::Vector3f& contact_pos, const sead::Vector3f& direction) {
    notifyDebugMaybe();
    if (!canBeAffectedBy(element))
        return;

    const f32 time = count / 30.0f;
    const f32 rate = mWorld->sub_7100D9A068();
    _c.set(0x10);
    if (mMaxWaterMass > 0.0f) {
        const f32 wetness = rate * depth_maybe / (mMaxWaterMass * 0.001f);
        mStateAccum.addWetness(sead::Mathf::clampMin(wetness, 0.0f));
    }

    const f32 prev_temperature = mTemperature;
    const f32 temperature = element->getTemperature();
    const f32 speed = element->getWindSpeed();
    const f32 area_diff = (temperature - prev_temperature) * mCrossSectionArea;
    const f32 speed_rate =
        sead::Mathf::clamp(sead::Mathf::clampMin(speed - 5.0f, 0.0f) / 30.0f, 0.0f, 1.0f);
    const f32 heat = time * (area_diff * (speed_rate * 5000.0f + 250.0f));
    mStateAccum.addHeat(mWorld->getHeatTransferSpeedRate() * heat);
    mStateAccum.addTemperature(temperature);

    const f32 power = rate * (speed * speed * 50.0f);
    mStateAccum.add70(contact_pos, power);
}

// NON_MATCHING: the print flags have internal linkage
bool Chemical::applyElectricity(chm::ElementInstance* element, f32 count) {
    notifyDebugMaybe();
    if (!canBeAffectedBy(element)) {
        notifyDebugMaybe();
        return false;
    }

    auto* source = element->getOwner();
    mStateAccum.setFlags(0x80);

    if (!hasMaterialAttribute(8) || hasMaterialAttribute(0x800) || mDisabledAttributesMaybe.isOn(4))
        return false;

    mStateAccum.addElectricity(source, false, mWorld->isDebugTargetMaybe(this));
    if (source->mVoltage >= mVoltage) {
        source->mStateAccum.setFlags(0x100);
        source->mStateAccum.setFlags(0x800);
    }

    auto* owner = element->getOwner();
    if (owner && owner->hasMaterialAttribute(0x4000) && owner->_c.isOn(0x40) &&
        !owner->isElectrifiable2()) {
        owner->resetVoltageMaybe();
    }

    if (element != mElectricity && element != _1f8 && element != _1f0 && source &&
        source->_c.isOn(0x40)) {
        mStateAccum.setFlags(0x10000);
    }
    mStateAccum.setFlags(0x800);

    if (sPrintElectricityMaybe || sPrintElectricity2Maybe) {
        // This is what is left of a debug print.
        if (const auto* other = element->getOwner()) {
            other->getPosition();
            getPosition();
            other->mHolder->getName().cstr();
            mHolder->getName().cstr();
        }
    }
    return true;
}

void Chemical::resetVoltageMaybe() {
    mCharge = 0.0f;
    mVoltage = 0.0f;
}

bool Chemical::sub_7100D93B90(chm::ElementInstance* element, f32 count) {
    notifyDebugMaybe();
    if (!canBeAffectedBy(element))
        return false;
    if (_c.isOn(0x10000000))
        return false;
    return applyElectricity(element, count);
}

void Chemical::applyShockWave(chm::ElementInstance* element, f32 count) {
    notifyDebugMaybe();
    if (!canBeAffectedBy(element))
        return;

    sead::Vector3f direction;
    const f32 speed =
        element->getElement()->getShockWave(&direction, getPosition(), this, mRadius) * 340.0f;
    mStateAccum.addShockWave(direction * speed);
}

void Chemical::applyIceMagic(chm::ElementInstance* element, f32 count) {
    notifyDebugMaybe();
    if (!canBeAffectedBy(element))
        return;

    if (!element->getOwner() || element->getOwner()->_c.isOff(0x40))
        return;

    mStateAccum.setFlags(0x200);
    if (element != mIceMagic)
        mStateAccum.setFlags(0x8000);
}

void Chemical::sub_7100D94094(chm::ElementInstance* element, f32 count, s32 level) {
    notifyDebugMaybe();
    if (!canBeAffectedBy(element))
        return;

    mStateAccum.add60(element->getDirection(), element->getId());
    if (level > 1)
        mStateAccum.setFlags(0x200000);
}

void Chemical::sub_7100D9427C(chm::ElementInstance* element, f32 count) {
    notifyDebugMaybe();
    if (!canBeAffectedBy(element))
        return;
    if (_c.isOff(0x28000))
        mStateAccum.setFlags(0x400);
}

void Chemical::setEnvOverride(f32 a, f32 b, f32 ratio, u8 type) {
    notifyDebugMaybe();
    if (mHolder && !mHolder->isAddedToWorld())
        return;
    if (mDisabledAttributesMaybe.isOn(0x20) || _c.isOn(0x40000000))
        return;
    if (mHolder && mHolder->m15())
        return;

    _c.set(8);
    _c8 = a;
    _cc = b;
    mEnvOverrideRatio = ratio;
    mEnvOverrideType = type;
}

void Chemical::sub_7100D944DC() {
    notifyDebugMaybe();
    mStateAccum.setFlags(0x20000);
}

f32 Chemical::sub_7100D945AC() const {
    return mVoltage * mCharge;
}

f32 Chemical::sub_7100D945BC(f32 a1, f32 a2, f32 a3) {
    if (a1 <= 0.0f || a2 <= 0.0f)
        return 0.0f;

    f32 amount = a3 / 30.0f * a1;
    f32 ratio = 1.0f;
    if (mVoltage < a2) {
        ratio = mVoltage / a2;
        amount *= ratio;
    }

    mCharge = sead::Mathf::clampMin(mCharge - amount, 0.0f);
    mVoltage = mCharge != 0.0f ? mCharge / mCapacitance : 0.0f;
    return ratio;
}

bool Chemical::sub_7100D94628(f32 value) {
    if (mHolder && mHolder->m26())
        return false;
    _1c4 = value;
    _bc.set(1);
    return true;
}

bool Chemical::requestLightningStrikeMaybe(bool force) {
    notifyDebugMaybe();
    if (!force && mHolder && mHolder->m26())
        return false;
    _bc.set(4);
    return true;
}

bool Chemical::isLightningStrikeTarget() const {
    return mWorld->isLightningStrikeEnabled() && mWorld->getLightningStrikeTarget() == this;
}

void Chemical::applyEnvFire(f32 count) {
    if (!mEnvInfo)
        return;

    s32 level = sub_7100D914C0();
    const auto* world_mgr = world::Manager::instance();
    if (world_mgr->getStageType() == StageType::MainFieldDungeon &&
        world_mgr->getRemainsType() == world::RemainsType::Fire) {
        if (_8.isOff(0x80))
            level = 0;
        else if (_bc.isOn(0x300))
            level = 0;
        else if (_c.isOn(0x400))
            level = 0;
    }

    if (level > 0)
        applyFire(nullptr, count, true, level, true);

    _bc.change(0x20, _bc.isOn(0x10));
    _bc.change(0x10, mFireProofLevel < level);
}

void Chemical::sub_7100D94848(f32 count) {
    applyEnvFire(count);
    mStateAccum.finishUpdate();
    _b8 = mStateAccum.getState()->flags.getDirect();
}

void Chemical::sub_7100D97578() {
    updatePhysicalProperties();
}

void Chemical::updateFromEnv() {
    if (_8.isOn(4) || !mWorld)
        return;
    if (mHolder && mHolder->m31())
        return;

    sub_7100D914C0();
    if (mEnvInfo)
        mWetRatio = mEnvInfo->rain_ratio_maybe;

    switch (mState) {
    case Neutral:
    case BurnOut:
        mTemperature = mOuterTemperature;
        break;

    case Burn:
        if (mWetRatio < 0.75f) {
            if (hasMaterialAttribute(0x10))
                explode();
            else
                burnOut();
        }
        break;

    default:
        break;
    }
}

void Chemical::sub_7100D9784C(s32 x) {
    if (mHolder && mHolder->isAddedToWorld() && mHolder)
        mHolder->m9(x);
}

}  // namespace ksys::act
