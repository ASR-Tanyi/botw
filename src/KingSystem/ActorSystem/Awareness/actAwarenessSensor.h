#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actDetectedAwarenessSources.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class AwarenessSensorParam;

enum class AwarenessSensorType : s32 {
    Sight = 0,
    Hearing = 1,
    Terror = 2,
    Worry = 3,
};

/// Detects awareness sources.
class AwarenessSensor {
    SEAD_RTTI_BASE(AwarenessSensor)
public:
    explicit AwarenessSensor(AwarenessSensorType type) : mType(type) {}
    virtual ~AwarenessSensor();

    /// Gets the parameters with the actual range (which depends on the weather).
    virtual bool getActualParam(AwarenessSensorParam* param) const = 0;
    virtual bool getParam(AwarenessSensorParam* param) const = 0;
    virtual bool setParam(const AwarenessSensorParam* param) = 0;
    virtual bool init_(s32 num_max, sead::Heap* heap) { return true; }
    virtual void finalize_() {}
    virtual void onStart() {}
    virtual bool isBusy() const { return false; }
    virtual bool cancel() { return true; }
    /// Adds the source if it can be detected.
    /// @param pos  The position that the source has requested.
    /// @param source_pos  The current position of the source.
    virtual void detect(AwarenessSource* source, const sead::Vector3f& pos,
                        const sead::Matrix34f& mtx, const sead::Matrix34f& source_mtx,
                        const sead::Vector3f& base_pos, const sead::Vector3f& source_pos, f32 level,
                        bool a8) = 0;
    virtual void onCalc() {}
    virtual f32 getRange() const = 0;
    /// @return the time after which the source is considered to be detected.
    virtual s32 getDelay(f32 level, f32 distance);
    virtual sead::BitFlag8* getFlagsMaybe() { return nullptr; }
    virtual void clearDetectedSources() { mSources.clear(); }

    bool init(s32 num_max, sead::Heap* heap);
    void start(s32 delay);
    void processSource(AwarenessSource* source, const sead::Vector3f& pos,
                       const sead::Matrix34f& mtx, const sead::Matrix34f& source_mtx,
                       const sead::Vector3f& base_pos, f32 level, bool a7);
    void calc(bool clear);

    /// @return the scale of the range.
    f32 getRangeScale() const;

    f32 getScale() const { return mScale; }
    void setScale(f32 scale) { mScale = scale; }
    void setIgnoreWeather(bool ignore) { mIgnoreWeather = ignore; }

    bool isEnabled() const { return mEnabled; }
    void enable() { mEnabled = true; }
    void disable() { mEnabled = false; }

    const DetectedAwarenessSources& getSources() const { return mSources; }
    DetectedAwarenessSource* getSource(s32 index) const {
        return mSources.size() > index ? mSources.get(index) : nullptr;
    }

    void clearSources() {
        mSources.clear();
        mNumCandidates = 0;
    }

protected:
    /// A source that will be detected after a delay.
    struct Candidate {
        Candidate& operator=(Candidate& other) {
            source = other.source;
            timer = other.timer;
            return *this;
        }

        DetectedAwarenessSource source;
        f32 timer = sead::Mathf::maxNumber();
        bool updated = false;
    };
    KSYS_CHECK_SIZE_NX150(Candidate, 0xb8);

    void addCandidate(const sead::Vector3f& pos, AwarenessSource* source,
                      const sead::Matrix34f& source_mtx, const sead::Matrix34f& mtx, s32 a5,
                      f32 level);

    /* 0x08 */ DetectedAwarenessSources mSources;
    /* 0x28 */ sead::Buffer<Candidate> mCandidates;
    /* 0x38 */ AwarenessSensorType mType;
    /* 0x3c */ s32 mNumCandidates = 0;
    /* 0x40 */ s32 mDelay = 0;
    /* 0x44 */ s32 _44 = -1;
    /* 0x48 */ s32 mDelayOverride = -1;
    /* 0x4c */ f32 mScale = 1.0f;
    /* 0x50 */ bool mEnabled = false;
    /* 0x51 */ bool mIgnoreWeather = false;
};

}  // namespace ksys::act
