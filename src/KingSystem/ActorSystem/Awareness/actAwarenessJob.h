#pragma once

#include <basis/seadTypes.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// Something that is processed by Awareness when it has enough time.
class AwarenessDeferredJob {
    SEAD_RTTI_BASE(AwarenessDeferredJob)
public:
    enum class State : s32 {
        Idle = 0,
        Queued = 1,
        Done = 2,
    };

    virtual ~AwarenessDeferredJob() { ; }
    virtual void process() = 0;

    AwarenessDeferredJob* next = nullptr;
    s32 cost = 1;
    State state = State::Idle;
};
KSYS_CHECK_SIZE_NX150(AwarenessDeferredJob, 0x18);

/// Checks whether a source can actually be detected.
class AwarenessSourceJob : public AwarenessDeferredJob {
    SEAD_RTTI_OVERRIDE(AwarenessSourceJob, AwarenessDeferredJob)
public:
    void set(AwarenessSource* source_, const sead::Vector3f& pos_,
             const sead::Matrix34f& source_mtx_, const sead::Matrix34f& mtx_,
             const sead::Vector3f& velocity_, s32 a6, f32 level_) {
        source.copyFrom(source_);
        pos = pos_;
        source_mtx = source_mtx_;
        mtx = mtx_;
        velocity = velocity_;
        _e8 = a6;
        level = level_;
        distance = (pos_ - mtx_.getTranslation()).length();
    }

    /* 0x018 */ AwarenessSource source;
    /* 0x070 */ sead::Vector3f pos = sead::Vector3f::zero;
    /* 0x07c */ sead::Matrix34f source_mtx = sead::Matrix34f::ident;
    /* 0x0ac */ sead::Matrix34f mtx = sead::Matrix34f::ident;
    /* 0x0dc */ sead::Vector3f velocity = sead::Vector3f::zero;
    /* 0x0e8 */ s32 _e8 = 0;
    /* 0x0ec */ f32 level = 0.0f;
    /* 0x0f0 */ f32 distance = sead::Mathf::maxNumber();
};
KSYS_CHECK_SIZE_NX150(AwarenessSourceJob, 0xf8);

/// Checks whether there is anything between a source and an actor.
class AwarenessSightRayCastJob : public AwarenessSourceJob {
    SEAD_RTTI_OVERRIDE(AwarenessSightRayCastJob, AwarenessSourceJob)
public:
    void process() override;

    void setRay(const sead::Vector3f& from_, const sead::Vector3f& to_) {
        from = from_;
        to = to_;
    }

    /* 0x0f8 */ BaseProcLink actor;
    /* 0x108 */ sead::Vector3f from;
    /* 0x114 */ sead::Vector3f to;
    /* 0x120 */ bool visible = false;
};
KSYS_CHECK_SIZE_NX150(AwarenessSightRayCastJob, 0x128);

}  // namespace ksys::act
