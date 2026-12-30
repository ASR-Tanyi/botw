#include "KingSystem/Chemical/chmElementInstance.h"
#include <gfx/seadColor.h>
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Chemical/chmObjectHolder.h"
#include "KingSystem/Chemical/chmShape.h"
#include "KingSystem/Chemical/chmSystem.h"
#include "KingSystem/Chemical/chmSystemConfig.h"
#include "KingSystem/Chemical/chmUtil.h"
#include "KingSystem/Chemical/chmWorld.h"

namespace ksys {

// 0x0000007100f3d304
s32 getSceneStatus();

}  // namespace ksys

namespace ksys::chm {

namespace {

struct ElementTypeInfo {
    const char* name;
    sead::Color4f color;
    f32 _18;
    f32 _1c;
    f32 _20;
    f32 _24;
};

/// Indexed by ElementType.
ElementTypeInfo sElementTypeInfo[] = {
    {"火", sead::Color4f::cWhite, 0.3f, 0.0f, 0.0f, 0.8f},
    {"水", sead::Color4f::cWhite, 0.0f, 0.0f, 0.6f, 0.8f},
    {"風", sead::Color4f::cWhite, 0.0f, 0.2f, 0.2f, 0.8f},
    {"電", sead::Color4f::cWhite, 0.2f, 0.2f, 0.0f, 0.8f},
    {"衝", sead::Color4f::cWhite, 0.2f, 0.2f, 0.2f, 0.8f},
    {"漏電", sead::Color4f::cWhite, 0.05f, 0.2f, 0.0f, 0.8f},
    {"氷魔", sead::Color4f::cYellow, 0.0f, 1.0f, 1.0f, 0.6f},
    {"突風", sead::Color4f::cYellow, 0.0f, 0.2f, 0.2f, 0.8f},
    {"火打", sead::Color4f::cWhite, 0.4f, 0.0f, 0.0f, 0.8f},
};

}  // namespace

ElementCreateArg::ElementCreateArg() = default;

ElementInstance::ElementInstance() = default;

ElementInstance::~ElementInstance() {
    notifyDebugMaybe();
    requestDelete(true);

    if (auto* element = mElement) {
        element->resetInstance();
        if (mFlags.isOff(0x10))
            delete element;
    }
}

inline void ElementInstance::notifyDebugMaybe() const {
    System::notifyDebugMaybe(this);
}

// NON_MATCHING: two checks are swapped
bool ElementInstance::requestDelete(bool immediately) {
    if (mFlags.isOn(0x10) && mElement) {
        mElement->resetInstance();
        mElement = nullptr;
    }

    if (immediately) {
        System::notifyDebugMaybe(this, __LINE__);
        if (mFlags.isOff(1)) {
            mFlags.set(1);
            mOwner = nullptr;
            if (mElement && mFlags.isOff(0x10))
                return mElement->requestDelete();
        } else {
            if (mElement && mFlags.isOff(0x10))
                return mElement->requestDelete();
        }
    } else {
        System::notifyDebugMaybe(this, __LINE__);
        mFlags.set(4);
        mOwner = nullptr;
    }
    return true;
}

void ElementInstance::resetElement() {
    if (mElement) {
        auto* element = mElement;
        mElement = nullptr;
        element->resetInstance();
    }
}

void ElementInstance::expire() {
    mFlags.set(8);
    if (mElement)
        mElement->onExpired();
}

void ElementInstance::onDelete() {
    if (mElement && mFlags.isOff(0x10))
        mElement->onDelete();
    mFlags.set(1);
}

// NON_MATCHING: the calls to notifyDebugMaybe are merged
void ElementInstance::init(const ElementCreateArg& arg, World* world) {
    mConfig = &SystemConfig::instance()->getElement(arg.name);
    mFlags.makeAllZero();
    mOwner = arg.owner;
    mId = arg.id;
    mWorld = world;
    _78 = arg._28;

    if (mId != 0)
        mFlags.set(0x40);
    else if (mOwner)
        mId = mOwner->getId();

    if (mOwner) {
        if (mOwner->_8.isOn(0x40))
            mFlags.set(0x400);
        System::notifyDebugMaybe(this, __LINE__);
    } else {
        System::notifyDebugMaybe(this, __LINE__);
    }

    mLifeFrames = mConfig->life_frames.ref();
    mFlags.change(0x200, mLifeFrames == 1.0f);
    mTemperature = mConfig->temperature.ref();
    _38 = 0.0f;
    mWettingRate = mConfig->wetting_rate.ref();
    mWindSpeed = mConfig->wind_speed.ref();
    mElectricCharge = mConfig->electric_charge.ref();
    mShockWaveSpeed = mConfig->shock_wave_speed.ref();
    mFireLevel = mConfig->fire_level.ref();
    resetAccumulators();
    mDirection = sead::Vector3f::ez;
    mFlags.change(0x80, getSceneStatus() == 1);
}

const sead::Vector3f& ElementInstance::getPosition() const {
    if (mElement)
        return mElement->getPosition();
    return sead::Vector3f::zero;
}

void ElementInstance::applyElement(ElementInstance* other, [[maybe_unused]] f32 count) {
    if (mOwner && mOwner->_bc.isOn(0x400))
        return;
    if (!mElement || !mElement->m10())
        return;
    if (mFlags.isOn(1) || other->mFlags.isOn(1))
        return;
    if (getType() != ElementType::Water)
        return;

    switch (other->getType()) {
    case ElementType::Air:
        if (mWorld->getFlags().isOff(0x100000)) {
            sead::Vector3f direction;
            const f32 speed =
                other->mElement->getWind(&direction, mElement->getPosition(), nullptr);
            const f32 power = speed * speed * 0.05f;
            const sead::Vector3f force = other->mDirection * power;
            _64 += force * mElement->m23() * mWorld->sub_7100D9A068();
        }
        break;
    case ElementType::IceMagic:
        if (!other->mOwner || other->mOwner->_c.isOn(0x40)) {
            _58.set(4);
            _70 = -273.15f;
        }
        break;
    default:
        return;
    }

    f32 rate = 1.0f;
    const f32 temperature =
        other->mElement->getTemperature(&rate, mElement->getPosition(), nullptr) * rate;
    _58.set(4);
    if (_74 < temperature)
        _74 = temperature;
    if (_70 > temperature)
        _70 = temperature;
}

// NON_MATCHING: redundant loads of the owner's flags
void ElementInstance::applyTo(act::Chemical* object, f32 count, bool force, bool a4,
                              bool force_fire, const sead::Vector3f& contact_pos,
                              const sead::Vector3f& direction) {
    if (mWorld->isDebugTargetMaybe(object)) {
        notifyDebugMaybe();
        mWorld->sub_7100D9D520();
    }

    if (!mElement || (!force && !mElement->m10()))
        return;
    if (mFlags.isOn(1))
        return;
    if (!object->_8.isOn(2) || object->_8.isOn(4))
        return;

    if (object->_c.isOn(0x20000000) && mOwner && mOwner->_c.isOn(0x20000000)) {
        object->applyElectricity(this, count);
        _58.set(8);
        return;
    }

    const bool is_cool_air = getType() == ElementType::Air && mElement->m25() == 2;

    if (mOwner && mOwner->_c.isOn(0x20) && !force && !is_cool_air) {
        if (!(mOwner->_c.isOnAll(0x840) && mOwner->_c.isOn(0x28000) && object->_c.isOn(0x80000))) {
            if (object->hasMaterialAttribute(0x10000))
                return;
            if (object->_c.isOn(0x1000))
                return;
        }
    }

    a4 |= is_cool_air;
    if (!a4) {
        if (mOwner && mOwner->mId == object->mId)
            return;
        if (mId != 0 && (mId == object->mId || mId == object->mLightningId))
            return;

        if (!force && object->_c.isOn(0x80) && mOwner && mOwner->_c.isOn(0x40)) {
            if (object->_c.isOff(0x8000))
                return;
            if (sub_7100D998B4(mOwner, object))
                return;
        }

        if (mOwner) {
            if (mOwner->hasMaterialAttribute(0x4000)) {
                if (mOwner->_c.isOn(0x28000) && object->_c.isOn(0x28000))
                    return;
                if (mOwner->_c.isOn(0x50000) && object->_c.isOn(0x50000))
                    return;
            }
            if (mOwner->_c.isOn(0x800) && object->_c.isOn(0x800))
                return;
            if (mOwner->_c.isOn(0x10000) && object->_c.isOn(0x10000))
                return;
        }
    }

    if (object->hasMaterialAttribute(0x800))
        _58.set(2);

    if (mOwner && !force && object->mHolder->m29() && mOwner->mHolder->m29()) {
        const bool owner_flag = mOwner->_bc.isOn(0x300) | mOwner->_c.isOn(0x400);
        const bool object_flag = object->_bc.isOn(0x300);
        if (owner_flag != object_flag && !object->mHolder->m27(mOwner))
            return;
    }

    const f32 rate = mElement->m20(object);
    switch (getType()) {
    case ElementType::Fire:
        object->applyFire(this, count, force_fire, 0, false);
        break;
    case ElementType::Water: {
        const f32 time = count / 30.0f;
        const f32 area = rate * (object->mCrossSectionArea * object->mShape->getElementOcclusion());
        const f32 volume = mWettingRate * (time * (mWindSpeed * area));
        const f32 depth = object->hasMaterialAttribute(0x800) ? 0.02f : volume;
        if (mWorld->getFlags().isOff(0x100000))
            _60 += depth;
        object->applyWater(this, count, depth, contact_pos, direction);
        break;
    }
    case ElementType::Air:
        object->applyAir(this, count);
        if (mConfig->effect_type.ref() == 1)
            _5c += rate * (object->mCrossSectionArea * object->mShape->getElementOcclusion());
        break;
    case ElementType::Electricity:
        if (mOwner && mOwner->_bc.isOn(8))
            object->sub_7100D944DC();
        if (!a4 && mOwner) {
            if (mOwner->mChargeSourceId != 0 && mOwner->mChargeSourceId == object->mId)
                return;
            if (!mOwner->isElectrifiableBy(object))
                return;
        }
        if (object->applyElectricity(this, count))
            _58.set(8);
        break;
    case ElementType::ShockWave:
        object->applyShockWave(this, count);
        break;
    case ElementType::ElectricLeak:
        if (!mOwner)
            return;
        if (mOwner->mChargeSourceId != 0 && mOwner->mChargeSourceId == object->mId)
            return;
        if (!mOwner->isElectrifiableBy(object))
            return;
        if (object->sub_7100D93B90(this, count))
            _58.set(8);
        break;
    case ElementType::IceMagic:
        object->applyIceMagic(this, count);
        break;
    case ElementType::Gust:
        object->sub_7100D94094(this, count, mElement->m26());
        break;
    case ElementType::Flint:
        object->sub_7100D9427C(this, count);
        break;
    }
}

void ElementInstance::updatePosition() {
    if (mElement)
        mElement->updatePosition();
}

void ElementInstance::calc(f32 count) {
    if (mOwner && mOwner->_bc.isOn(0x400))
        return;

    const f32 time = count / 30.0f;
    if (mOwner && mFlags.isOff(0x40))
        mId = mOwner->mId;

    if (mFlags.isOn(1))
        return;

    bool active = true;
    if (mElement) {
        if (mElement->m10()) {
            switch (getType()) {
            case ElementType::Air:
                if (mElement && mConfig->effect_type.ref() == 1) {
                    const f32 volume = time * (_5c * mWindSpeed);
                    mWindSpeed *= 1.0f - volume / mElement->m22();
                }
                break;
            case ElementType::Water:
                _38 -= _60;
                if (_38 < 0.0f)
                    _38 = 0.0f;
                break;
            default:
                break;
            }

            if (mLifeFrames > 0.0f) {
                mLifeFrames -= count;
                if (mFlags.isOn(0x200) ? mLifeFrames < 1.0f : mLifeFrames <= 0.0f) {
                    notifyDebugMaybe();
                    mFlags.set(8);
                    mLifeFrames = 0.0f;
                }
            }

            _48 = mElement->getPosition();
            _54 = mElement->m24();
        }

        if (mElement) {
            mElement->calc(count);
            if (mFlags.isOn(1))
                return;
            active = mElement->m10();
        }
    }

    if (active && mFlags.isOnAll(4 | 8))
        requestDelete(true);

    resetAccumulators();
}

void ElementInstance::printStatus(s32 idx) {
    sead::FixedSafeString<1024> str;
    str.appendWithFormat("[%03d]", idx);
    const auto& pos = getPosition();
    str.appendWithFormat("( %7.1f, %5.1f, %7.1f )", pos.x, pos.y, pos.z);
    printStatus(&str);
}

void ElementInstance::printStatus(sead::BufferedSafeString* str) const {
    const u32 type = mConfig->type.ref();

    if (mOwner && mOwner->_bc.isOn(0x400))
        str->append("[止]");
    if (mFlags.isOn(0x100))
        str->append("[演]");

    str->appendWithFormat("[GID%s%3x][%s] ", mFlags.isOn(0x40) ? "=" : ":", mId,
                          sElementTypeInfo[type].name);

    switch (getType()) {
    case ElementType::Electricity:
    case ElementType::ElectricLeak:
        if (mElectricCharge > 0.0f) {
            if (auto* owner = mOwner) {
                str->appendWithFormat("[%d] ", owner->mElectricityLevel);
                str->appendWithFormat("%x: ", owner->mChargeId);
                str->appendWithFormat("電圧:%05.1f%sV, ", getSiValue(owner->mVoltage),
                                      getSiPrefix(owner->mVoltage));
            }
        }
        break;
    case ElementType::Air:
        if (mConfig->effect_type.ref() == 2 && _78 == 2) {
            if (mTemperature > 10.0f)
                str->appendWithFormat("%4.1f℃ (暖気)", mTemperature);
            if (mTemperature < 10.0f)
                str->appendWithFormat("%4.1f℃ (冷気)", mTemperature);
        }
        if (mWindSpeed > 0.0f)
            str->appendWithFormat("%.1fm/s, ", mWindSpeed);
        break;
    default:
        if (mConfig->attribute.ref() & 1)
            str->appendWithFormat("外気温, ");
        else
            str->appendWithFormat("%.1f℃, ", mTemperature);
        if (mFireLevel != 0)
            str->appendWithFormat("Lv.%d, ", mFireLevel);
        if (mWettingRate > 0.0f)
            str->appendWithFormat("%.1f％, ", mWettingRate);
        if (_38 > 0.0f)
            str->appendWithFormat("%.1fm3, ", _38);
        if (mWindSpeed > 0.0f)
            str->appendWithFormat("%.1fm/s, ", mWindSpeed);
        if (mShockWaveSpeed > 0.0f)
            str->appendWithFormat("%.1fMa, ", mShockWaveSpeed);
        if (mLifeFrames > 0.0f)
            str->appendWithFormat("%.1fL, ", mLifeFrames);
        break;
    }

    str->appendWithFormat("%s", mFlags.isOn(1) ? "[滅]" :
                                mFlags.isOn(8) ? "[死]" :
                                mFlags.isOn(4) ? "[独]" :
                                                 "");
}

void ElementInstance::updateDebugColor(s32 idx) {
    if (mElement)
        mElement->updateDebugColor(idx);
}

void ElementInstance::drawDebug(agl::DrawContext* context, s32 idx, f32 scale) {
    if (mElement)
        mElement->m12(idx);
    getPosition();
}

}  // namespace ksys::chm
