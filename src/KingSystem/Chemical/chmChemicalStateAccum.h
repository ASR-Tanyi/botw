#pragma once

#include <container/seadBuffer.h>
#include <cstring>
#include <limits>
#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Chemical;
}

namespace ksys::chm {

class ElementInstance;

/// Adds a vector to another one. For components that have the same sign, the maximum is used.
// 0x0000007100d997b4
void addMaxVector(sead::Vector3f* out, const sead::Vector3f& value);

/// Everything that affected a chemical object since its last update.
struct ChemicalState {
    /* 0x00 */ ElementInstance* fire;
    /* 0x08 */ ElementInstance* electricity;
    /* 0x10 */ sead::BitFlag32 flags;
    /* 0x14 */ u8 air_type;
    /* 0x15 */ u8 air_level;
    // FIXME: figure out the difference
    /* 0x16 */ u8 fire_level1;
    /* 0x17 */ u8 fire_level2;
    /* 0x18 */ u8 fire_level3;
    /* 0x1c */ u32 charge_id;
    /* 0x20 */ f32 voltage;
    /* 0x24 */ f32 heat;
    /* 0x28 */ f32 max_temperature_diff;
    /* 0x2c */ f32 min_temperature_diff;
    /* 0x30 */ f32 ice_melt_ratio;
    /* 0x34 */ f32 wetness;
    /* 0x38 */ f32 ignition_count;
    /* 0x3c */ sead::Vector3f wind;
    /* 0x48 */ sead::Vector3f _48;
    /* 0x54 */ sead::Vector3f shock_wave;
    /* 0x60 */ sead::Vector3f _60;
    /* 0x6c */ u32 _6c;
    /* 0x70 */ sead::Vector3f _70;
    /* 0x7c */ f32 _7c;
};
KSYS_CHECK_SIZE_NX150(ChemicalState, 0x80);

class ChemicalStateAccum {
public:
    ChemicalStateAccum() {
        mFireLevel = 0;
        mElectricityLevel = 0xff;
        mSourceId = 0;
    }
    virtual ~ChemicalStateAccum() { freeBuffer(); }

    void allocBuffer(sead::Heap* heap) {
        mBuffer.buffer.tryAllocBuffer(sizeof(ChemicalState), heap, 0x20);
        mState = reinterpret_cast<ChemicalState*>(mBuffer.buffer.getBufferPtr());
    }

    void freeBuffer() { mBuffer.buffer.freeBuffer(); }

    void setName(const sead::SafeString& name) {
        mName = name.cstr();
        clear();
        finishUpdate();
    }

    void clear() {
        std::memset(mBuffer.buffer.getBufferPtr(), 0, u32(mBuffer.buffer.size()));
        mElectricityLevel = 0xff;
        mMaxTemperature = -std::numeric_limits<f32>::max();
        mMinTemperature = std::numeric_limits<f32>::max();
        mFireDistanceMaybe = std::numeric_limits<f32>::max();
    }

    /// Discards the state of the previous update if that has not been done yet.
    ChemicalState* edit() {
        if (mFlags.isOn(1)) {
            if (mFlags.isOn(2)) {
                mState->electricity = nullptr;
                mState->fire = nullptr;
            } else {
                clear();
            }
        }
        mFlags.reset(1 | 2);
        return mState;
    }

    /// Requests the current state to be discarded the next time the state is modified.
    void finishUpdate() {
        edit();
        mFlags.set(1);
    }

    /// Adds the electricity of another object.
    bool addElectricity(const act::Chemical* source, bool unused, bool debug);

    const ChemicalState* getState() const { return mState; }
    void setFlags(u32 flags) { edit()->flags.set(flags); }
    void addIceMeltRatio(f32 ratio) { edit()->ice_melt_ratio += ratio; }
    void addWetness(f32 wetness) { edit()->wetness += wetness; }
    void addIgnitionCount(f32 count) { edit()->ignition_count += count; }

    void addWind(const sead::Vector3f& wind) { addMaxVector(&edit()->wind, wind); }
    void setAir(u8 type, u8 level) {
        edit()->air_type = type;
        mState->air_level = level;
    }

    void add48(const sead::Vector3f& value) { addMaxVector(&edit()->_48, value); }
    void addShockWave(const sead::Vector3f& wave) { addMaxVector(&edit()->shock_wave, wave); }

    void add60(const sead::Vector3f& value, u32 id) {
        addMaxVector(&edit()->_60, value);
        mState->_6c = id;
    }

    void add70(const sead::Vector3f& value, f32 power) {
        edit();
        if (mState->_7c < power) {
            mState->_7c = power;
            mState->_70 = value;
        }
    }

    void addHeat(f32 heat) {
        edit();
        if (sead::Mathf::abs(heat) > std::numeric_limits<f32>::max())
            return;
        mState->heat += heat;
    }

    void addTemperature(f32 temperature) {
        edit();
        if (mMaxTemperature < temperature)
            mMaxTemperature = temperature;
        if (mMinTemperature > temperature)
            mMinTemperature = temperature;
    }

    bool setFireLevel(s32 level, bool from_env) {
        auto* state = edit();
        if (from_env) {
            if (state->fire_level2 >= level)
                return false;
            state->fire_level2 = level;
        } else {
            if (state->fire_level1 >= level)
                return false;
            state->fire_level1 = level;
        }
        return true;
    }

    void setFire(ElementInstance* fire, s32 level, f32 distance, bool from_env);

    u8 getFireLevel() const { return mFireLevel; }
    f32 getMaxTemperature() const { return mMaxTemperature; }

private:
    friend class act::Chemical;

    struct Buffer {
        virtual ~Buffer() { buffer.freeBuffer(); }
        sead::Buffer<u8> buffer;
    };

    /* 0x08 */ Buffer mBuffer;
    /* 0x20 */ ChemicalState* mState = nullptr;
    /* 0x28 */ const char* mName = "(null)";
    /* 0x30 */ sead::BitFlag8 mFlags{1};
    /* 0x31 */ u8 mFireLevel;
    /* 0x32 */ u8 mElectricityLevel;
    /* 0x34 */ u32 mSourceId;
    /* 0x38 */ f32 mMaxTemperature = -std::numeric_limits<f32>::max();
    /* 0x3c */ f32 mMinTemperature = std::numeric_limits<f32>::max();
    /* 0x40 */ f32 mFireDistanceMaybe = std::numeric_limits<f32>::max();
};
KSYS_CHECK_SIZE_NX150(ChemicalStateAccum, 0x48);

}  // namespace ksys::chm
