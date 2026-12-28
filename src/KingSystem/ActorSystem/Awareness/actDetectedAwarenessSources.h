#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class AwarenessFilter;

/// A source that has been detected by a sensor.
struct DetectedAwarenessSource {
    DetectedAwarenessSource() = default;
    DetectedAwarenessSource(const DetectedAwarenessSource& other)
        : mtx(other.mtx), _88(other._88), velocity(other.velocity), _a0(other._a0), _a4(other._a4),
          mDistanceMaybe(other.mDistanceMaybe) {
        source = const_cast<AwarenessSource&>(other.source);
    }

    DetectedAwarenessSource& operator=(DetectedAwarenessSource& other) {
        source = other.source;
        mtx = other.mtx;
        _88 = other._88;
        velocity = other.velocity;
        _a0 = other._a0;
        _a4 = other._a4;
        mDistanceMaybe = other.mDistanceMaybe;
        return *this;
    }

    /* 0x00 */ AwarenessSource source;
    /* 0x58 */ sead::Matrix34f mtx = sead::Matrix34f::ident;
    /* 0x88 */ sead::Vector3f _88;
    /* 0x94 */ sead::Vector3f velocity;
    /* 0xa0 */ s32 _a0 = 0;
    /* 0xa4 */ f32 _a4 = 0;
    /* 0xa8 */ f32 mDistanceMaybe = 0;
};
KSYS_CHECK_SIZE_NX150(DetectedAwarenessSource, 0xb0);

class DetectedAwarenessSources : public sead::ObjArray<DetectedAwarenessSource> {
public:
    DetectedAwarenessSources();
    ~DetectedAwarenessSources();

    void finalize();
    bool init(s32 num_max, sead::Heap* heap);

    void add(AwarenessSource* source, const sead::Vector3f& a2, const sead::Matrix34f& mtx,
             const sead::Vector3f& velocity, s32 a5, f32 a6, f32 distance);
    void add(const sead::Vector3f& a2, AwarenessSource* source, const sead::Matrix34f& mtx,
             const sead::Vector3f& velocity, s32 a5, f32 a6, f32 distance);
    /// Inserts a source. The sources are sorted by their distances and only the closest ones are
    /// kept.
    void addSorted(DetectedAwarenessSource& source);
    void sub_7100D78E2C();
    /// @return nullptr if the index is invalid.
    DetectedAwarenessSource* get(s32 index) const;
    /// Finds the next source that matches the filter.
    /// @return nullptr if there are no more matching sources.
    DetectedAwarenessSource* findNext(AwarenessFilter* filter) const;
};

}  // namespace ksys::act
