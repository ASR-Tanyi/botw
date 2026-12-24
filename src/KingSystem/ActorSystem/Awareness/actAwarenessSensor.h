#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadObjArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"

namespace ksys::act {

class AwarenessFilter;
class AwarenessSensorParamMaybe;

enum class AwarenessSensorType : s32 {
    Sight = 0,
    Hearing = 1,
    Terror = 2,
    Worry = 3,
};

/// A source that has been detected by a sensor.
// TODO: incomplete
struct DetectedAwarenessSource {
    /* 0x00 */ AwarenessSource source;
    /* 0x58 */ sead::Matrix34f mtx;
    /* 0x88 */ sead::Vector3f _88;
    /* 0x94 */ u8 _94[0xa0 - 0x94];
    /* 0xa0 */ s32 _a0;
    /* 0xa4 */ f32 _a4;
    /* 0xa8 */ f32 mDistanceMaybe;
};

class DetectedAwarenessSources : public sead::ObjArray<DetectedAwarenessSource> {
public:
    /// @return nullptr if the index is invalid.
    DetectedAwarenessSource* get(s32 index) const;
    /// Finds the next source that matches the filter.
    /// @return nullptr if there are no more matching sources.
    DetectedAwarenessSource* findNext(AwarenessFilter* filter) const;
};

/// Detects awareness sources.
// TODO: incomplete
class AwarenessSensor {
    SEAD_RTTI_BASE(AwarenessSensor)
public:
    // FIXME: figure out the names, the return types and the parameters
    virtual ~AwarenessSensor();
    virtual bool m4(AwarenessSensorParamMaybe* param);
    virtual bool getParamMaybe(AwarenessSensorParamMaybe* param) const;
    virtual bool setParamMaybe(const AwarenessSensorParamMaybe& param);
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual bool m11();
    virtual void m12();
    virtual void m13();
    virtual f32 getRangeMaybe() const;
    virtual void m15();
    virtual sead::BitFlag8* getFlagsMaybe();

    f32 getScale() const { return mScale; }
    void setScale(f32 scale) { mScale = scale; }

    bool isEnabled() const { return mEnabled; }
    void enable() { mEnabled = true; }
    void disable() { mEnabled = false; }

    const DetectedAwarenessSources& getSources() const { return mSources; }

    void clearSources() {
        mSources.clear();
        _3c = 0;
    }

private:
    /* 0x08 */ DetectedAwarenessSources mSources;
    /* 0x28 */ sead::Buffer<AwarenessSource> _28;
    /* 0x38 */ u32 _38;
    /* 0x3c */ u32 _3c;
    /* 0x40 */ u8 _40[0x4c - 0x40];
    /* 0x4c */ f32 mScale;
    /* 0x50 */ bool mEnabled;
};

}  // namespace ksys::act
